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

// TODO: Implement Reader/Writer thread functinality, with RW-lock
// Implement semaphores for mapping P1's writer to P2's reader, and the opposite

int program_instance;

void *write_routine(void *arg) {
    printf("Entering writer\n");
    Message *interfaces = (Message *)arg;
    Message tosend = (Message)interfaces[0];
    Message handoff = (Message)interfaces[1];

    char txt[256] = "Initial writer text value";
    char tmp[256];
    while (strcmp(txt, "TERM")) {
        printf("Give string:\n");
        scanf("%s", txt);
        msg_Send(txt, &tosend->out_text);
    }

    printf("P%d Writer: Terminating\n", program_instance);

    return NULL;
}

void *read_routine(void *arg) {

    Message *interfaces = (Message *)arg;
    Message sent = (Message)interfaces[0];
    Message handoff = (Message)interfaces[1];

    char txt[256] = "Initial reader text value";
    while (strcmp(txt, "TERM")) {
        msg_Recv(txt, &sent->in_text);
        printf("P%d received from ENC%d: %s\n", program_instance, program_instance, txt);
    }

    printf("P%d Reader: Terminating\n", program_instance);

    return NULL;
}

int main(int argc, char *argv[]) {
    printf("Starting main\n");

    if (argc != 2) {
        perror("Program must be called as ./proc <instance>");
        return 1;
    }

    program_instance = atoi(argv[1]);

    pthread_t thread_handle[2];
    int x = 0;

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

    Message handoff = malloc(sizeof(struct message));
    sem_init(&handoff->in_text.buf_empt, 0, 1);
    sem_init(&handoff->in_text.buf_full, 0, 0);

    Message interfaces[2] = {mesg, handoff};

    // Start reader/writer threads
    pthread_create(&thread_handle[1], NULL, read_routine, (void *)interfaces);
    pthread_create(&thread_handle[0], NULL, write_routine, (void *)interfaces);

    // Join reader/writer threads
    if (pthread_join(thread_handle[1], NULL) == 0) {
        printf("P%d reader terminated succesfully\n", program_instance);
    }
    pthread_join(thread_handle[0], NULL);

    printf("P%d terminates\n", program_instance);

    // Clearing used memory
    munmap(mesg, sizeof(struct message));

    return 0;
}
