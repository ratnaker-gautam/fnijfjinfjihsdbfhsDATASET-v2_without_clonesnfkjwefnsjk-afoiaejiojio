//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_KEY 0xdeadbeef
#define MSG_LEN 1024

struct message {
    char *data;
    size_t len;
};

int main() {
    key_t key = SHM_KEY;
    int shmid = shmget(key, MSG_LEN, IPC_CREAT | 0644);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    // Create a shared memory segment
    char *shm = shmat(shmid, NULL, 0);
    if (shm == NULL) {
        perror("shmat");
        return 1;
    }

    // Set up a message buffer
    struct message *msg = (struct message *)shm;
    msg->data = "Hello, world!";
    msg->len = strlen(msg->data);

    // Send the message to another process
    int pid = fork();
    if (pid == 0) {
        // Child process
        int shmid_recv = shmget(key, MSG_LEN, IPC_CREAT | 0644);
        if (shmid_recv == -1) {
            perror("shmget");
            return 1;
        }
        char *shm_recv = shmat(shmid_recv, NULL, 0);
        if (shm_recv == NULL) {
            perror("shmat");
            return 1;
        }
        recv_message(shm_recv);
        return 0;
    } else {
        // Parent process
        wait(NULL);
    }

    // Clean up
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}

void recv_message(char *shm) {
    printf("Received message: %s\n", shm);
    free(shm);
}