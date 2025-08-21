//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <string.h>

#define SEM_KEY 0x12345678
#define SEM_SIZE 3
#define MSG_KEY 0x87654321
#define MSG_SIZE 10

int main() {
    int semid, msgid;
    int i;

    // create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666);
    if (shmid == -1) {
        printf("Error creating shared memory segment\n");
        exit(1);
    }

    // create a semaphore set
    semid = semget(SEM_KEY, SEM_SIZE, IPC_CREAT | 0666);
    if (semid == -1) {
        printf("Error creating semaphore set\n");
        exit(1);
    }

    // initialize the semaphore set
    for (i = 0; i < SEM_SIZE; i++) {
        semctl(semid, i, SETVAL, 0);
    }

    // create a message queue
    msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // send a message to the message queue
    char msg[] = "Hello, world!";
    msgsnd(msgid, msg, strlen(msg), 0);

    // receive a message from the message queue
    char buf[MSG_SIZE];
    msgrcv(msgid, buf, MSG_SIZE, 0, 0);
    printf("Received message: %s\n", buf);

    return 0;
}