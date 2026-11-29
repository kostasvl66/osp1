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
#define CHANPATH "/home/kostas/Desktop/SCHOOL/OS/p1/bld/chan"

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
    printf("Shutting down ENC%d\n", *x);

    x = NULL;
    return NULL;
}

void *init_chan(void *args) {
    int y;
    switch (y = fork()) {
    case 0:
        execl(CHANPATH, CHANPATH, NULL);
    default:
        wait(NULL);
    }
    printf("Shutting down CHAN\n");

    return NULL;
}

int main(void) {

    // Initializing message interfaces
    Message penc1mesg = msg_Init(SHM_PENC1);   // Interface between P1 and ENC1
    Message enc1chmesg = msg_Init(SHM_ENC1CH); // Interface between ENC1 and CHAN
    Message penc2mesg = msg_Init(SHM_PENC2);   // Interface between P2 and ENC2
    Message enc2chmesg = msg_Init(SHM_ENC2CH); // Interface between ENC2 and CHAN

    pthread_t thread_handle[3];
    int enc_inst[2];

    // Starting init threads for ENC1 and ENC2
    // TODO: change 1 to 2 for both ENC instances to run
    for (long i = 0; i < 1; i++) {
        enc_inst[i] = i + 1;
        pthread_create(&thread_handle[i], NULL, init_enc, (void *)&enc_inst[i]);
    }
    // pthread_create(&thread_handle[2], NULL, init_chan, NULL);

    // Joining init threads for ENC1/2 and CHAN
    pthread_join(thread_handle[0], NULL);
    // pthread_join(thread_handle[1], NULL); // TODO: remove comment for both ENC instances to run
    // pthread_join(thread_handle[2], NULL);

    // Clearing memory
    printf("Start clears memory\n");
    msg_Destroy(penc1mesg, SHM_PENC1);
    msg_Destroy(enc1chmesg, SHM_ENC1CH);
    msg_Destroy(penc2mesg, SHM_PENC2);
    msg_Destroy(enc2chmesg, SHM_ENC2CH);
    printf("Start terminates\n");

    return 0;
}
