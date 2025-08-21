//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <errno.h>

#define KEY 12345
#define PERMS 0666
#define SHM_SIZE 1024

int main() {
    int shmid, semid;
    char *shm;
    struct sembuf ops[2];

    // Create shared memory segment
    shmid = shmget(KEY, SHM_SIZE, IPC_CREAT | PERMS);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory segment
    shm = shmat(shmid, NULL, 0);
    if (shm == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Create semaphore set
    semid = semget(KEY, 1, IPC_CREAT | PERMS);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize semaphore
    ops[0].sem_num = 0;
    ops[0].sem_op = 1;
    ops[0].sem_flg = 0;
    if (semop(semid, ops, 1) == -1) {
        perror("semop");
        exit(1);
    }

    // Send data to child process
    sprintf(shm, "Hello, world!");

    // Decrement semaphore to signal child process
    ops[0].sem_num = 0;
    ops[0].sem_op = -1;
    ops[0].sem_flg = 0;
    if (semop(semid, ops, 1) == -1) {
        perror("semop");
        exit(1);
    }

    // Wait for child process to finish
    ops[0].sem_num = 0;
    ops[0].sem_op = 0;
    ops[0].sem_flg = 0;
    if (semop(semid, ops, 1) == -1) {
        perror("semop");
        exit(1);
    }

    // Detach shared memory segment
    if (shmdt(shm) == -1) {
        perror("shmdt");
        exit(1);
    }

    // Destroy shared memory segment
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(1);
    }

    // Destroy semaphore set
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl");
        exit(1);
    }

    return 0;
}