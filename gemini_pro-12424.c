//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define CHILD_COUNT 3

int main() {
    // Create a semaphore
    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | IPC_EXCL | 0600);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }
    // Initialize the semaphore to 1
    semctl(semid, 0, SETVAL, 1);

    // Create children
    for (int i = 0; i < CHILD_COUNT; i++) {
        if (fork() == 0) {
            // Child process
            while (1) {
                // Wait for semaphore
                struct sembuf sb;
                sb.sem_num = 0;
                sb.sem_op = -1;
                sb.sem_flg = 0;
                if (semop(semid, &sb, 1) == -1) {
                    perror("semop");
                    exit(1);
                }
                // Critical section
                printf("Child %d: I am in the critical section!\n", i);
                sleep(1);
                // Release semaphore
                sb.sem_op = 1;
                if (semop(semid, &sb, 1) == -1) {
                    perror("semop");
                    exit(1);
                }
            }
            exit(0);
        }
    }

    // Parent process
    while (wait(NULL) != -1);

    // Remove semaphore
    semctl(semid, 0, IPC_RMID);

    return 0;
}