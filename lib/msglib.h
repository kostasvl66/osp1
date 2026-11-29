#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <wait.h>

#define SHM_FD "msg_shm" // HACK: Needs to be removed later, kept only for debugging
#define SHM_PENC1 "p1enc1_shm"
#define SHM_PENC2 "p2enc2_shm"
#define SHM_ENC1CH "enc1ch_shm"
#define SHM_ENC2CH "enc2ch_shm"

// TODO: Add in/out functionality to struct for more organized IPC

typedef struct text_buffer {
    char buf[256];
    pthread_mutex_t mtx;
    sem_t buf_empt;
    sem_t buf_full;
} *Text;

typedef struct message {
    char text[256]; // HACK: Needs to be removed later, kept only for debugging
    struct text_buffer in_text;
    struct text_buffer out_text;
    int id;
} *Message;

typedef struct routine_args {
    Message from;
    Message to;
    Message handoff;
} *Arguments;

Message msg_Init(char shm_fd[]);

Message msg_Open(char shm_fd[]);

int msg_Send(char *text, Text buff);

int msg_Recv(char *text, Text buff);

int msg_Destroy(Message msg, char shm_fd[]);
