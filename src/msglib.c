#include "../lib/msglib.h"
#include "stdlib.h"
#include <pthread.h>
#include <semaphore.h>
#include <string.h>

Message msg_Init(char shm_fd[]) {
    // Shared memory file destriptor initialization
    int fd = shm_open(shm_fd, O_CREAT | O_RDWR, 0666);
    ftruncate(fd, sizeof(struct message));

    // Shared memory object initialization
    Message msg = mmap(NULL, sizeof(*msg), PROT_WRITE | PROT_READ, MAP_SHARED, fd, 0);
    close(fd);

    // Mutex initialization
    pthread_mutex_init(&msg->in_text.mtx, NULL);
    pthread_mutex_init(&msg->out_text.mtx, NULL);

    // "Empty" semaphore initialized as "1", since object contains no text
    sem_init(&msg->in_text.buf_empt, 1, 1);
    sem_init(&msg->out_text.buf_empt, 1, 1);

    // "Full" semaphore initialized as "0", since object contains no text
    sem_init(&msg->in_text.buf_full, 1, 0);
    sem_init(&msg->out_text.buf_full, 1, 0);

    return msg;
}

Message msg_Open(char shm_fd[]) {

    // Shared memory file destriptor initialization
    int fd = shm_open(shm_fd, O_RDWR, 0666);

    // Shared memory object initialization
    Message msg = mmap(NULL, sizeof(*msg), PROT_WRITE | PROT_READ, MAP_SHARED, fd, 0);
    close(fd);

    return msg;
}

int msg_Send(char *text, Text buff) {
    // Writer waits for buffer to be empty
    // printf("Send Waiting on empty buffer\n");
    sem_wait(&buff->buf_empt);

    pthread_mutex_lock(&buff->mtx);
    strcpy(buff->buf, text);
    pthread_mutex_unlock(&buff->mtx);

    // Writer notes buffer as full
    // printf("Send Posting on full buffer\n");
    sem_post(&buff->buf_full);

    return 0;
}

int msg_Recv(char *text, Text buff) {
    // Reader waits for buffer to be full
    // printf("Recv Waiting on full buffer\n");
    sem_wait(&buff->buf_full);

    pthread_mutex_lock(&buff->mtx);
    strcpy(text, buff->buf);
    pthread_mutex_unlock(&buff->mtx);

    // Reader notes buffer as empty
    // printf("Recv Posting on empt buffer\n");
    sem_post(&buff->buf_empt);

    return 0;
}

int msg_Destroy(Message msg, char shm_fd[]) {
    // Destroy semaphores
    sem_destroy(&msg->in_text.buf_empt);
    sem_destroy(&msg->in_text.buf_full);
    sem_destroy(&msg->out_text.buf_empt);
    sem_destroy(&msg->out_text.buf_full);

    pthread_mutex_destroy(&msg->in_text.mtx);
    pthread_mutex_destroy(&msg->out_text.mtx);

    // Clear used memory
    munmap(msg, sizeof(*msg));
    shm_unlink(shm_fd);

    return 0;
}
