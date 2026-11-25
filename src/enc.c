#include "../lib/msglib.h"
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

int main(int argc, char *argv[]) {

    int inst = atoi(argv[1]);
    printf("I am ENC instance: %d\n", inst);

    Message p1mesg = msg_Open(SHM_PENC1);

    char txt2[256] = "Initial txt value";
    while (strcmp(txt2, "term")) {
        msg_Recv(txt2, &p1mesg->in_text);
        printf("ENC reading through SHM_PENC1: %s\n", txt2);
    }

    // Clearing memory
    munmap(p1mesg, sizeof(struct message));

    return 0;
}
