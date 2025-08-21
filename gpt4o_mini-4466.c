//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <string.h>

#define SHM_SIZE 1024
#define SEM_KEY 1234
#define SHM_KEY 5678
#define TOTAL_ITEMS 10

struct sembuf sem_wait = {0, -1, 0};
struct sembuf sem_signal = {0, 1, 0};

void init_semaphore(int semid) {
    semctl(semid, 0, SETVAL, 1);
}

void producer(int shmid) {
    char *shm_ptr = (char *)shmat(shmid, NULL, 0);
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    init_semaphore(semid);

    for (int i = 0; i < TOTAL_ITEMS; i++) {
        semop(semid, &sem_wait, 1); // P operation
        snprintf(shm_ptr, SHM_SIZE, "Item %d", i + 1);
        printf("Produced: %s\n", shm_ptr);
        semop(semid, &sem_signal, 1); // V operation
        sleep(1);
    }

    shmdt(shm_ptr);
}

void consumer(int shmid) {
    char *shm_ptr = (char *)shmat(shmid, NULL, 0);
    int semid = semget(SEM_KEY, 1, 0666);

    for (int i = 0; i < TOTAL_ITEMS; i++) {
        semop(semid, &sem_wait, 1); // P operation
        printf("Consumed: %s\n", shm_ptr);
        semop(semid, &sem_signal, 1); // V operation
        sleep(1);
    }

    shmdt(shm_ptr);
}

int main() {
    int shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    // Create child processes
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process is Consumer
        consumer(shmid);
        exit(0);
    } else {
        // Parent process is Producer
        producer(shmid);
        wait(NULL); // Wait for child to finish
    }

    // Cleanup
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semget(SEM_KEY, 1, 0666), 0, IPC_RMID);

    return 0;
}