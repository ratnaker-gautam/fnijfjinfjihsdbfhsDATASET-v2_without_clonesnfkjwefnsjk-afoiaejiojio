//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/msg.h>

#define MAX_SIZE 1024
#define SEM_NAME "/my_semaphore"
#define SHM_NAME "/my_shared_memory"
#define MSG_NAME "/my_message_queue"

int main() {
    int sem_id;
    int shm_id;
    int msg_id;
    char *shm_ptr;
    char buffer[MAX_SIZE];

    // Create a semaphore for synchronization
    sem_id = semget(IPC_PRIVATE, 1, 0666 | IPC_CREAT);
    if (sem_id == -1) {
        printf("Error creating semaphore\n");
        exit(1);
    }

    // Initialize the semaphore to 0
    if (semctl(sem_id, 0, SETVAL, 0) == -1) {
        printf("Error initializing semaphore\n");
        exit(1);
    }

    // Create a shared memory segment
    shm_id = shmget(IPC_PRIVATE, MAX_SIZE, 0666 | IPC_CREAT);
    if (shm_id == -1) {
        printf("Error creating shared memory\n");
        exit(1);
    }

    // Attach the shared memory segment to our process
    shm_ptr = (char *)shmat(shm_id, NULL, 0);
    if (shm_ptr == (char *)-1) {
        printf("Error attaching shared memory\n");
        exit(1);
    }

    // Create a message queue
    msg_id = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send a message to the message queue
    if (msgsnd(msg_id, (void *)buffer, MAX_SIZE, 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message from the message queue
    if (msgrcv(msg_id, (void *)buffer, MAX_SIZE, 0, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Detach the shared memory segment
    if (shmdt(shm_ptr) == -1) {
        printf("Error detaching shared memory\n");
        exit(1);
    }

    // Remove the semaphore, shared memory segment, and message queue
    if (semctl(sem_id, 0, IPC_RMID) == -1) {
        printf("Error removing semaphore\n");
        exit(1);
    }
    if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
        printf("Error removing shared memory\n");
        exit(1);
    }
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}