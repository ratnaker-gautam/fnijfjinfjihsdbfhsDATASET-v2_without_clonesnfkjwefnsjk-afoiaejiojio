//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define SEM_KEY 6999
#define SHM_KEY 7999
#define SEM_ID ((key_t)SEM_KEY)
#define SHM_ID ((key_t)SHM_KEY)
#define SEM_SIZE 3
#define SHM_SIZE 100

int main() {
    int shmid, semid;
    char *shm_ptr;
    struct sembuf sem_op;

    shmid = shmget(SHM_ID, SHM_SIZE, IPC_CREAT | 0777);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    shm_ptr = (char *)shmat(shmid, NULL, 0);
    if (shm_ptr == (char *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    printf("Shared memory attached at %p\n", shm_ptr);

    semid = semget(SEM_ID, SEM_SIZE, IPC_CREAT | 0777);
    if (semid == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }

    semctl(semid, 0, SETVAL, 0);
    semctl(semid, 1, SETVAL, 1);
    semctl(semid, 2, SETVAL, 0);

    printf("Semaphore created\n");

    while (TRUE) {
        sleep(1);
        sem_op.sem_op = -1;
        sem_op.sem_flg = 0;
        semop(semid, &sem_op, 1);

        sprintf(shm_ptr, "Hello, World! %d", rand() % 1000);
        printf("Shared memory updated\n");
    }

    return 0;
}