#include "../lib/msglib.h"
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <wait.h>

int program_instance;

void *write_routine(void *arg) {
    Message tosend = (Message)arg;

    char txt[256] = "Initial writer text value";
    while (strcmp(txt, "TERM")) {
        printf("Give string:\n");
        scanf("%s", txt);
        msg_Send(txt, &tosend->out_text);
    }

    return NULL;
}

void *read_routine(void *arg) {
    Message sent = (Message)arg;

    char txt[256] = "Initial reader text value";
    while (strcmp(txt, "TERM")) {
        msg_Recv(txt, &sent->in_text);
        printf("Received Message: %s\n", txt);
    }

    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        perror("Program must be called as ./proc <instance>");
        return 1;
    }

    program_instance = atoi(argv[1]);

    pthread_t thread_handle[2];

    // Initializing shared memory
    Message mesg;
    switch (program_instance) {
    case 1:
        mesg = msg_Open(SHM_PENC1);
        break;
    case 2:
        mesg = msg_Open(SHM_PENC2);
        break;
    default:
        perror("Program instance must be ./proc 1 or ./proc 2");
        return 1;
    }

    // Start reader/writer threads
    pthread_create(&thread_handle[1], NULL, read_routine, (void *)mesg);
    pthread_create(&thread_handle[0], NULL, write_routine, (void *)mesg);

    // Join reader/writer threads
    pthread_join(thread_handle[1], NULL);
    pthread_join(thread_handle[0], NULL);

    printf("P%d terminates\n", program_instance);

    // Clearing used memory
    munmap(mesg, sizeof(struct message));

    return 0;
}
