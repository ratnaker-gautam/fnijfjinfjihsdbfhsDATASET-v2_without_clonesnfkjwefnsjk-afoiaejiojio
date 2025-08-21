//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <string.h>

#define SHM_SIZE 1024  // Size of shared memory
#define MSG_COUNT 5    // Number of messages to send

// Function to generate messages
void create_messages(char messages[MSG_COUNT][SHM_SIZE]) {
    for (int i = 0; i < MSG_COUNT; i++) {
        snprintf(messages[i], SHM_SIZE, "Message %d from the producer!", i + 1);
    }
}

// Producer process
void producer(int shmid) {
    char (*messages)[SHM_SIZE] = shmat(shmid, NULL, 0);
    if (messages == (void *) -1) {
        perror("shmat");
        exit(1);
    }

    printf("Producer: Creating messages...\n");
    create_messages(messages);

    printf("Producer: Messages written to shared memory:\n");
    for (int i = 0; i < MSG_COUNT; i++) {
        printf("%s\n", messages[i]);
    }

    shmdt(messages);
}

// Consumer process
void consumer(int shmid) {
    char (*messages)[SHM_SIZE] = shmat(shmid, NULL, 0);
    if (messages == (void *) -1) {
        perror("shmat");
        exit(1);
    }

    printf("\nConsumer: Reading messages from shared memory...\n");
    for (int i = 0; i < MSG_COUNT; i++) {
        printf("Consumer received: %s\n", messages[i]);
    }

    shmdt(messages);
}

int main() {
    int shmid;

    // Creating shared memory segment
    shmid = shmget(IPC_PRIVATE, SHM_SIZE * MSG_COUNT, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    // Forking to create Producer and Consumer processes
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid > 0) {  // Parent process: Producer
        producer(shmid);
        wait(NULL);  // Wait for the Consumer process to finish

        // Clean up shared memory
        shmctl(shmid, IPC_RMID, NULL);
        printf("\nProducer: Shared memory segment cleaned up. Exiting...\n");
    } else {  // Child process: Consumer
        // Adding some delay to ensure Producer runs first
        sleep(1);
        consumer(shmid);
    }

    return 0;
}