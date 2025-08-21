//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SEM_ID 0xABCD
#define SHM_ID 0x1234
#define SHM_SIZE 1024

int main() {
    int shm_id, sem_id;
    char *shm_ptr;
    pid_t child_pid;

    sem_id = semget(SEM_ID, 1, 0666);
    if (sem_id == -1) {
        printf("Error creating semaphore\n");
        exit(1);
    }

    shm_id = shmget(SHM_ID, SHM_SIZE, 0666);
    if (shm_id == -1) {
        printf("Error creating shared memory\n");
        exit(1);
    }

    shm_ptr = shmat(shm_id, 0, 0);
    if ((int)shm_ptr == -1) {
        printf("Error attaching shared memory\n");
        exit(1);
    }

    child_pid = fork();
    if (child_pid == 0) {
        // Child process
        sleep(2);
        printf("Child process writing to shared memory\n");
        sprintf(shm_ptr, "Hello from child process");
        semctl(sem_id, 0, SETVAL, 1);
        exit(0);
    } else {
        // Parent process
        sleep(3);
        printf("Parent process reading from shared memory\n");
        semctl(sem_id, 0, GETVAL);
        printf("Shared memory content: %s\n", shm_ptr);
        wait(NULL);
        exit(0);
    }

    return 0;
}