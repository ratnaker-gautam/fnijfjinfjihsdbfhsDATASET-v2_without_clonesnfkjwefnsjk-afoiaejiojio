//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1024

typedef struct {
    int id;
    char message[MAX_SIZE];
} MESSAGE;

int main() {
    int shmid, msqid;
    void *shmaddr;
    char *shmptr;
    MESSAGE *msgptr;
    int i, j;
    pid_t pid;

    // Create shared memory segment
    if ((shmid = shmget(IPC_PRIVATE, MAX_SIZE, 0666)) == -1) {
        printf("Failed to create shared memory segment\n");
        exit(1);
    }

    // Attach shared memory segment to process
    if ((shmaddr = shmat(shmid, NULL, 0)) == (void*)-1) {
        printf("Failed to attach shared memory segment\n");
        exit(1);
    }
    shmptr = (char*)shmaddr;

    // Create message queue
    if ((msqid = msgget(IPC_PRIVATE, 0666)) == -1) {
        printf("Failed to create message queue\n");
        exit(1);
    }

    // Fork child process
    if ((pid = fork()) == -1) {
        printf("Failed to fork child process\n");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        // Send message to parent process
        for (i = 0; i < 5; i++) {
            sprintf(shmptr, "Child %d: Hello, world!\n", i + 1);
            msgsnd(msqid, (void*)shmptr, MAX_SIZE, 0);
            usleep(100000);
        }

        // Detach shared memory segment
        if (shmdt(shmaddr) == -1) {
            printf("Failed to detach shared memory segment\n");
            exit(1);
        }

        // Exit child process
        exit(0);
    }

    // Parent process
    for (j = 0; j < 5; j++) {
        // Receive message from child process
        if (msgrcv(msqid, (void*)msgptr, MAX_SIZE, 0, 0) == -1) {
            printf("Failed to receive message\n");
            exit(1);
        }

        // Print message
        printf("Received message: %s", msgptr->message);
    }

    // Detach shared memory segment
    if (shmdt(shmaddr) == -1) {
        printf("Failed to detach shared memory segment\n");
        exit(1);
    }

    // Destroy message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Failed to destroy message queue\n");
        exit(1);
    }

    return 0;
}