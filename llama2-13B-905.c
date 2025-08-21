//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define MESSAGE_SIZE 1024
#define MAX_PROCESSES 4

typedef struct {
    int pid;
    char message[MESSAGE_SIZE];
} message_t;

int main() {
    key_t key = IPC_PRIVATE;
    int shm_id = shmget(key, sizeof(message_t), IPC_CREAT | 0644);
    if (shm_id == -1) {
        perror("shmget");
        return 1;
    }

    // Create a shared memory segment
    void *shm_ptr = shmat(shm_id, NULL, 0);
    if (shm_ptr == (void *) -1) {
        perror("shmat");
        return 1;
    }

    // Create a message to be sent
    char message[] = "Hello, world!";
    message_t *msg = (message_t *) shm_ptr;
    msg->pid = getpid();
    strcpy(msg->message, message);

    // Send the message to other processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (fork() == 0) {
            // Child process
            wait(NULL);
            recv_message(shm_id, msg);
            printf("%s\n", msg->message);
            exit(0);
        } else {
            // Parent process
            wait(NULL);
        }
    }

    return 0;
}

void recv_message(key_t key, message_t *msg) {
    int shm_id = shmget(key, sizeof(message_t), IPC_PRIVATE);
    if (shm_id == -1) {
        perror("shmget");
        return;
    }

    void *shm_ptr = shmat(shm_id, NULL, 0);
    if (shm_ptr == (void *) -1) {
        perror("shmat");
        return;
    }

    // Receive the message from other processes
    msg = (message_t *) shm_ptr;
    printf("%s\n", msg->message);

    // Send an acknowledgement message back to the sender
    char acknowledgement[] = "Message received!";
    msg->pid = getpid();
    strcpy(msg->message, acknowledgement);
    shmdt(shm_ptr);
    shmctl(shm_id, IPC_PRIVATE, 0);
}