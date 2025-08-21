//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <string.h>

#define SIZE 10

typedef struct {
    int id;
    char name[20];
} person;

int main() {
    int shmid;
    key_t key;
    person *shm;

    // Create shared memory segment
    key = ftok("./", 'a');
    if ((shmid = shmget(key, sizeof(person) * SIZE, IPC_CREAT | 0666)) == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory segment to process
    shm = (person *) shmat(shmid, NULL, 0);
    if ((void *) -1 == shm) {
        perror("shmat");
        exit(1);
    }

    // Initialize shared memory with data
    for (int i = 0; i < SIZE; i++) {
        sprintf(shm[i].name, "Person %d", i+1);
    }

    // Fork child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process writes to shared memory
        sleep(1);
        for (int i = 0; i < SIZE; i++) {
            sprintf(shm[i].name, "Child %d", i+1);
        }
        exit(0);
    } else {
        // Parent process reads from shared memory
        sleep(2);
        for (int i = 0; i < SIZE; i++) {
            printf("Name: %s\n", shm[i].name);
        }
        exit(0);
    }

    return 0;
}