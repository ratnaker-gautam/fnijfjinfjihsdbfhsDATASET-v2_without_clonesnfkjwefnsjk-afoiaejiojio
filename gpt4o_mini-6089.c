//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>

#define SHM_SIZE 1024
#define SEM_NAME "/my_semaphore"
#define MAX_NUMBERS 10

struct shared_data {
    int numbers[MAX_NUMBERS];
    int count;
};

void initialize_shared_memory(int *shmid, struct shared_data **data) {
    *shmid = shmget(IPC_PRIVATE, sizeof(struct shared_data), IPC_CREAT | 0666);
    if (*shmid < 0) {
        perror("shmget");
        exit(1);
    }
    *data = shmat(*shmid, NULL, 0);
    if (*data == (void *) -1) {
        perror("shmat");
        exit(1);
    }
    (*data)->count = 0; // Initialize count to 0
}

void create_semaphore(sem_t **sem) {
    *sem = sem_open(SEM_NAME, O_CREAT | O_EXCL, 0644, 1);
    if (*sem == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }
}

void writer_process(struct shared_data *data, sem_t *sem) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        int random_num = rand() % 100; // Generate random number
        sem_wait(sem); // Wait for semaphore
        data->numbers[data->count++] = random_num; // Write to shared memory
        printf("Writer: Wrote %d to shared memory (count: %d)\n", random_num, data->count);
        sem_post(sem); // Release semaphore
        sleep(1); // Sleep for a second to simulate workload
    }
}

void reader_process(struct shared_data *data, sem_t *sem) {
    sleep(2); // Ensure the writer starts first
    int total = 0;

    for (int i = 0; i < MAX_NUMBERS; i++) {
        sem_wait(sem); // Wait for semaphore
        if (i < data->count) { // Make sure there are numbers to read
            total += data->numbers[i];
            printf("Reader: Read %d from shared memory\n", data->numbers[i]);
        }
        sem_post(sem); // Release semaphore
        sleep(1); // Sleep for a second to simulate processing time
    }

    double average = (double)total / data->count;
    printf("Reader: The average of the numbers is %.2lf\n", average);
}

int main() {
    int shmid;
    struct shared_data *data;
    sem_t *sem;

    initialize_shared_memory(&shmid, &data);
    create_semaphore(&sem);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child process: writer
        srand(getpid());
        writer_process(data, sem);
        exit(0);
    } else {
        // Parent process: reader
        reader_process(data, sem);
        
        // Cleanup
        wait(NULL); // Wait for the child process to finish
        sem_close(sem);
        sem_unlink(SEM_NAME);
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}