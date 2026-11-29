#include "../lib/msglib.h"
#include <pthread.h>
#include <stdlib.h>

void *send_routine(void *args) {
    Arguments info = (Arguments)args;
    Message from = info->from;
    Message to = info->to;
    Message msg = info->handoff;

    char tmp[256];
    while (strcmp(msg->in_text.buf, "TERM")) {
        msg_Recv(tmp, &msg->in_text);
        msg_Send(tmp, &to->in_text);
    }

    return NULL;
}

void *recv_routine(void *args) {
    Arguments info = (Arguments)args;
    Message from = info->from;
    Message to = info->to;
    Message msg = info->handoff;

    char tmp[256];
    while (strcmp(msg->in_text.buf, "TERM")) {
        // Receive from ENC1/2, then send to msg
        msg_Recv(tmp, &from->out_text);
        msg_Send(tmp, &msg->in_text);
    }

    return NULL;
}

// TODO: 4 threads, 2(r/w) for each pair of ENC(ENC1 -> ENC2 and ENC2 -> ENC1)

int main(void) {
    printf("Starting CHAN\n");
    pthread_t thread_handle[4];

    Message enc1mesg = msg_Open(SHM_ENC1CH);
    Message enc2mesg = msg_Open(SHM_ENC2CH);

    // HACK: Currently just a feedback loop from on P instance to itself
    Arguments chp = malloc(sizeof(struct routine_args));
    chp->from = enc1mesg;
    chp->to = enc1mesg;
    chp->handoff = malloc(sizeof(struct message));
    sem_init(&chp->handoff->in_text.buf_empt, 0, 1);
    sem_init(&chp->handoff->in_text.buf_full, 0, 0);

    // Starting send/receive threads
    pthread_create(&thread_handle[0], NULL, send_routine, (void *)chp);
    pthread_create(&thread_handle[1], NULL, recv_routine, (void *)chp);

    // pthread_create(&thread_handle[2], NULL, recv_routine, (void *)enc1mesg);
    // pthread_create(&thread_handle[3], NULL, send_routine, (void *)enc1mesg);

    // Joining send/receive threads
    pthread_join(thread_handle[0], NULL);
    pthread_join(thread_handle[1], NULL);

    // pthread_join(thread_handle[2], NULL);
    // pthread_join(thread_handle[3], NULL);

    munmap(enc1mesg, sizeof(struct message));
    munmap(enc2mesg, sizeof(struct message));

    return 0;
}
