#include "../lib/msglib.h"
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

int inst;

void *sender_routine(void *args) {
    Message send = (Message)args;
    char txt2[256] = "Initial sender value";
    while (strcmp(send->out_text.buf, "term")) {
        msg_Send(txt2, &send->out_text);
        printf("ENC%d sending through SHM_PENC1: %s\n", inst, txt2);
    }
    return NULL;
}

void *receiver_routine(void *args) {
    Message recv = (Message)args;
    char txt2[256] = "Initial receiver value";
    while (strcmp(txt2, "term")) {
        msg_Recv(txt2, &recv->in_text);
        printf("ENC%d reading through SHM_PENC1: %s\n", inst, txt2);
        msg_Send(txt2, &recv->out_text);
    }

    return NULL;
}

int main(int argc, char *argv[]) {

    pthread_t thread_handle[2];
    inst = atoi(argv[1]);
    printf("I am ENC instance: %d\n", inst);

    Message mesg = msg_Open(SHM_PENC1);

    // Start receiver/sender threads
    pthread_create(&thread_handle[0], NULL, receiver_routine, (void *)mesg);
    // pthread_create(&thread_handle[1], NULL, sender_routine, (void *)mesg); // HACK: Uncomment later

    // Join receiver/sender threads
    pthread_join(thread_handle[0], NULL);
    // pthread_join(thread_handle[1], NULL); // HACK: Uncomment later

    // Clearing memory
    munmap(mesg, sizeof(struct message));

    return 0;
}
