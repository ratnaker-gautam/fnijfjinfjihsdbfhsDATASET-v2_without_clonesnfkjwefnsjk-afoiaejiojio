//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define SEM_KEY 1234
#define SEM_ID 0

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    int semid;
    int i;
    int status;

    // Create a semaphore set
    semid = semget(SEM_KEY, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        printf("Error creating semaphore\n");
        exit(1);
    }

    // Initialize the semaphore set
    for (i = 0; i < 2; i++) {
        union semun init = { 0 };
        if (semctl(semid, i, SETVAL, init) == -1) {
            printf("Error initializing semaphore\n");
            exit(1);
        }
    }

    // Fork a child process
    switch (fork()) {
        case 0:
            // Child process
            printf("Child process\n");
            break;
        case -1:
            // Error forking process
            printf("Error forking process\n");
            exit(1);
        default:
            // Parent process
            printf("Parent process\n");
            break;
    }

    // Wait for the child process to finish
    wait(&status);

    // Remove the semaphore set
    if (semctl(semid, 0, IPC_RMID, NULL) == -1) {
        printf("Error removing semaphore\n");
        exit(1);
    }

    return 0;
}