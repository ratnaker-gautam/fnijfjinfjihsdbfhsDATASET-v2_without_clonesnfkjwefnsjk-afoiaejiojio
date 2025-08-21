//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SHM_NAME "my_shm_region"
#define MSG_SIZE 1024

void *shm_region;
int shm_fd;

void create_shm_region() {
    key_t key = IPC_PRIVATE;
    shm_fd = shmget(key, 4096, IPC_CREAT | 0644);
    if (shm_fd < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    shm_region = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm_region == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
}

void send_message(const char *message) {
    int len = strlen(message);
    write(shm_fd, message, len);
}

char *receive_message(void) {
    char buffer[MSG_SIZE];
    read(shm_fd, buffer, MSG_SIZE);
    return buffer;
}

int main() {
    create_shm_region();

    // Parent process
    send_message("Hello, child!");

    // Child process
    char *message = receive_message();
    printf("Received message: %s\n", message);

    return 0;
}