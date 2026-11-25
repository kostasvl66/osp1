#include "../lib/msglib.h"
#include <bits/pthreadtypes.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <wait.h>

#define ENCPATH "/home/kostas/Desktop/SCHOOL/OS/p1/bld/enc"

// TODO: Make it so an instance of ./start runs, launching separate instances ./enc 1/2
// then ./proc 1/2 are run separately, communicating with ./enc 1/2 through hard-coded descriptors
void *init_enc(void *arg) {
    int *x = (int *)arg;
    printf("Initializing ENC: %d\n", *x);
    int y;
    char strx[2];
    switch (y = fork()) {
    case 0:
        sprintf(strx, "%d", *x);
        execl(ENCPATH, ENCPATH, strx, NULL);
    default:
        wait(NULL);
    }
    printf("Shutting down ENC: %d\n", *x);

    x = NULL;
    return NULL;
}

int main(void) {

    Message p1mesg = msg_Init(SHM_PENC1);
    // munmap(p1mesg, sizeof(*p1mesg));

    pthread_t thread_handle[2];
    int enc_inst[2];

    // Starting init threads for ENC1 and ENC2
    // TODO: change 1 to 2 for both ENC instances to run
    for (long i = 0; i < 1; i++) {
        enc_inst[i] = i + 1;
        pthread_create(&thread_handle[i], NULL, init_enc, (void *)&enc_inst[i]);
    }

    // Joining init threads for ENC1 and ENC2
    pthread_join(thread_handle[0], NULL);
    // pthread_join(thread_handle[1], NULL); // TODO: remove comment for both ENC instances to run

    // Clearing memory
    msg_Destroy(p1mesg, SHM_PENC1);
    printf("Start terminates\n");

    return 0;
}
