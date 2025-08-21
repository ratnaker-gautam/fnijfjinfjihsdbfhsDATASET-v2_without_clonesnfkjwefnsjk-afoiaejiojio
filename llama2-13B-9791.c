//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <unistd.h>

#define SHM_SIZE 1024
#define MSG_SIZE 256

void *shm;
int shmid;

void create_shm(void)
{
    key_t key = IPC_PRIVATE;
    shm = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, -1, 0);
    if (shm == MAP_FAILED) {
        perror("mmap() failed");
        exit(EXIT_FAILURE);
    }
    shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0644);
    if (shmid < 0) {
        perror("shmget() failed");
        exit(EXIT_FAILURE);
    }
}

void send_message(const char *message)
{
    int len = strlen(message);
    if (write(shmid, message, len) != len) {
        perror("write() failed");
    }
}

char *receive_message(void)
{
    char buffer[MSG_SIZE];
    int len = read(shmid, buffer, MSG_SIZE);
    if (len < 0) {
        perror("read() failed");
        return NULL;
    }
    return buffer;
}

int main(int argc, char *argv[])
{
    create_shm();

    // Start the first process
    printf("First process started\n");

    // Send a message to the second process
    send_message("Hello from the first process!");

    // Wait for the second process to receive the message
    char *message = receive_message();
    if (message == NULL) {
        perror("Receive message failed");
        exit(EXIT_FAILURE);
    }

    // Print the received message
    printf("Received message: %s\n", message);

    // Clean up
    munmap(shm, SHM_SIZE);
    shmctl(shmid, IPC_RMID, 0);

    return 0;
}