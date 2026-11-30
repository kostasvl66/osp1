#include "../lib/msglib.h"
#include <semaphore.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

int inst;

void *sender_routine(void *args) {
    Arguments info = (Arguments)args;
    Message from = info->from;
    Message to = info->to;
    Message msg = info->handoff;

    char tmp[256];
    while (strcmp(tmp, "TERM")) {
        msg_Recv(tmp, &msg->in_text);
        msg_Send(tmp, &to->in_text);
        printf("ENC%d sender sending to CHAN: %s\n", inst, tmp);
    }

    return NULL;
}

void *receiver_routine(void *args) {
    Arguments info = (Arguments)args;
    Message from = info->from;
    Message to = info->to;
    Message msg = info->handoff;

    char tmp[256];
    while (strcmp(tmp, "TERM")) {
        // Receive from P1/2 or CHAN, then send to msg
        msg_Recv(tmp, &from->out_text);
        printf("ENC%d received: %s\n", inst, tmp);
        msg_Send(tmp, &msg->in_text);
        printf("ENC%d receiver shared msg with sender\n", inst);
    }

    return NULL;
}

// TODO: Set up queues for communication between:
// CHAN-receiver and P1-sender
// P1-receiver and CHAN-sender

// TODO: Set up both sides of communication

int main(int argc, char *argv[]) {

    pthread_t thread_handle[4];
    inst = atoi(argv[1]);
    printf("I am ENC instance: %d\n", inst);

    // Initializing shared memory
    Message mesg;
    Message chan_mesg;
    switch (inst) {
    case 1:
        mesg = msg_Open(SHM_PENC1);
        chan_mesg = msg_Open(SHM_ENC1CH);
        break;
    case 2:
        mesg = msg_Open(SHM_PENC2);
        chan_mesg = msg_Open(SHM_ENC2CH);
        break;
    default:
        perror("Program instance must be ./enc 1 or ./enc 2");
        return 1;
    }

    // Interface - buffer pairs
    Arguments pch; // Pair receiving from P1/2 and sending to CH
    pch = malloc(sizeof(struct routine_args));
    pch->from = mesg;
    pch->to = chan_mesg;
    pch->handoff = malloc(sizeof(struct message));
    sem_init(&pch->handoff->in_text.buf_empt, 0, 1);
    sem_init(&pch->handoff->in_text.buf_full, 0, 0);

    Arguments chp; // Pair receiving from CH and sending to P1/2
    chp = malloc(sizeof(struct routine_args));
    chp->from = chan_mesg;
    chp->to = mesg;
    chp->handoff = malloc(sizeof(struct message));
    sem_init(&chp->handoff->in_text.buf_empt, 0, 1);
    sem_init(&chp->handoff->in_text.buf_full, 0, 0);

    // Start receiver/sender threads
    pthread_create(&thread_handle[0], NULL, receiver_routine, (void *)pch);
    pthread_create(&thread_handle[1], NULL, sender_routine, (void *)chp);

    pthread_create(&thread_handle[2], NULL, receiver_routine, (void *)chp);
    pthread_create(&thread_handle[3], NULL, sender_routine, (void *)pch);

    // Join receiver/sender threads
    pthread_join(thread_handle[0], NULL);
    pthread_join(thread_handle[1], NULL);
    pthread_join(thread_handle[2], NULL);
    pthread_join(thread_handle[3], NULL);

    printf("ENC%d terminates\n", inst);

    // Clearing memory
    munmap(mesg, sizeof(struct message));
    munmap(chan_mesg, sizeof(struct message));

    return 0;
}
