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
        msg_Send(tmp, &to->out_text);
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
        msg_Recv(tmp, &from->in_text);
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
    Arguments p1p2 = malloc(sizeof(struct routine_args));
    p1p2->from = enc1mesg;
    p1p2->to = enc2mesg;
    p1p2->handoff = malloc(sizeof(struct message));
    sem_init(&p1p2->handoff->in_text.buf_empt, 0, 1);
    sem_init(&p1p2->handoff->in_text.buf_full, 0, 0);

    Arguments p2p1 = malloc(sizeof(struct routine_args));
    p2p1->from = enc2mesg;
    p2p1->to = enc1mesg;
    p2p1->handoff = malloc(sizeof(struct message));
    sem_init(&p2p1->handoff->in_text.buf_empt, 0, 1);
    sem_init(&p2p1->handoff->in_text.buf_full, 0, 0);

    // Starting send/receive threads
    pthread_create(&thread_handle[0], NULL, send_routine, (void *)p1p2);
    pthread_create(&thread_handle[1], NULL, recv_routine, (void *)p1p2);

    pthread_create(&thread_handle[2], NULL, send_routine, (void *)p2p1);
    pthread_create(&thread_handle[3], NULL, recv_routine, (void *)p2p1);

    // Joining send/receive threads
    pthread_join(thread_handle[0], NULL);
    pthread_join(thread_handle[1], NULL);

    pthread_join(thread_handle[2], NULL);
    pthread_join(thread_handle[3], NULL);

    munmap(enc1mesg, sizeof(struct message));
    munmap(enc2mesg, sizeof(struct message));

    return 0;
}
