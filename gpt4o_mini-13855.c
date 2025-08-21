//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>

#define SHM_SIZE 1024
#define SEM_PRODUCER "/sem_producer"
#define SEM_CONSUMER "/sem_consumer"

int main() {
    // Shared memory variables
    int shm_id;
    int *shm_ptr;
    
    // Semaphore variables
    sem_t *sem_producer;
    sem_t *sem_consumer;
    
    // Create shared memory
    shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget failed");
        exit(1);
    }
    
    shm_ptr = (int *)shmat(shm_id, NULL, 0);
    if (shm_ptr == (void *) -1) {
        perror("shmat failed");
        exit(1);
    }
    
    // Create semaphores
    sem_producer = sem_open(SEM_PRODUCER, O_CREAT, 0644, 0);
    sem_consumer = sem_open(SEM_CONSUMER, O_CREAT, 0644, 1);
    
    if (sem_producer == SEM_FAILED || sem_consumer == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    // Producer process
    if (pid == 0) {
        for (int i = 0; i < 10; i++) {
            int number = rand() % 100; // Generate random number
            
            sem_wait(sem_consumer); // Wait for consumer semaphore
            shm_ptr[i] = number;     // Place number in shared memory
            printf("Producer: Produced %d\n", number);
            sem_post(sem_producer);  // Signal producer semaphore
            sleep(1); // Sleep to simulate work
        }
        exit(0);
    }
    
    // Consumer process
    else {
        for (int i = 0; i < 10; i++) {
            sem_wait(sem_producer);  // Wait for producer semaphore
            int number = shm_ptr[i];  // Read number from shared memory
            printf("Consumer: Consumed %d\n", number);
            sem_post(sem_consumer);   // Signal consumer semaphore
            sleep(2); // Sleep to simulate work
        }
        wait(NULL); // Wait for producer to finish
    }

    // Clean up
    sem_close(sem_producer);
    sem_close(sem_consumer);
    sem_unlink(SEM_PRODUCER);
    sem_unlink(SEM_CONSUMER);
    
    shmdt(shm_ptr);
    shmctl(shm_id, IPC_RMID, NULL);
    
    return 0;
}