//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define MAX_NUMBERS 10
#define SEM_PRODUCE "/sem_produce"
#define SEM_CONSUME "/sem_consume"

// Shared Memory Structure
typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} SharedData;

void producer(SharedData *data, sem_t *sem_prod, sem_t *sem_cons) {
    srand(time(NULL)); // Seed random number generation
    for (int i = 0; i < MAX_NUMBERS; i++) {
        sem_wait(sem_prod); // Wait until producer can produce
        int num = rand() % 100; // Generate a random number
        data->numbers[i] = num;
        data->count++;
        printf("Producer: Produced %d\n", num);
        sem_post(sem_cons); // Signal consumer to consume
        sleep(1); // Sleep to simulate time taken to produce
    }
}

void consumer(SharedData *data, sem_t *sem_prod, sem_t *sem_cons) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        sem_wait(sem_cons); // Wait until there is something to consume
        int num = data->numbers[i];
        printf("Consumer: Consumed %d\n", num);
        sem_post(sem_prod); // Signal producer to produce
        sleep(2); // Sleep to simulate time taken to consume
    }
}

int main() {
    // Initialize shared memory
    int shm_fd = shm_open("shared_memory", O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(SharedData));
    SharedData *data = mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    
    // Initialize semaphores
    sem_t *sem_prod = sem_open(SEM_PRODUCE, O_CREAT, 0666, MAX_NUMBERS); 
    sem_t *sem_cons = sem_open(SEM_CONSUME, O_CREAT, 0666, 0);

    if (sem_prod == SEM_FAILED || sem_cons == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    // Fork the process to create producer and consumer
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process (Consumer)
        consumer(data, sem_prod, sem_cons);
        exit(0);
    } else {
        // Parent process (Producer)
        producer(data, sem_prod, sem_cons);
        wait(NULL); // Wait for the child process to finish
        
        // Cleanup
        sem_close(sem_prod);
        sem_close(sem_cons);
        sem_unlink(SEM_PRODUCE);
        sem_unlink(SEM_CONSUME);
        munmap(data, sizeof(SharedData));
        shm_unlink("shared_memory");
        printf("Main: Finished producing and consuming\n");
    }

    return 0;
}