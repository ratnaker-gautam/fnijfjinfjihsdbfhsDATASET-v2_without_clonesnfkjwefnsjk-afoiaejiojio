//Falcon-180B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define MAX_COMMAND_LENGTH 1024
#define SHM_KEY 0xdeadbeef
#define SHM_SIZE 1024

typedef struct {
    int shmid;
    char *shmaddr;
    size_t shmsize;
} shared_memory_t;

void init_shared_memory(shared_memory_t *shm) {
    shm->shmid = shmget(SHM_KEY, SHM_SIZE, 0666 | IPC_CREAT);
    if (shm->shmid == -1) {
        fprintf(stderr, "Error: could not create shared memory segment\n");
        exit(1);
    }
    shm->shmaddr = (char *)shmat(shm->shmid, NULL, 0);
    if (shm->shmaddr == (void *)-1) {
        fprintf(stderr, "Error: could not attach to shared memory segment\n");
        exit(1);
    }
    shm->shmsize = SHM_SIZE;
}

void destroy_shared_memory(shared_memory_t *shm) {
    if (shmdt(shm->shmaddr) == -1) {
        fprintf(stderr, "Error: could not detach from shared memory segment\n");
        exit(1);
    }
    if (shmctl(shm->shmid, IPC_RMID, NULL) == -1) {
        fprintf(stderr, "Error: could not remove shared memory segment\n");
        exit(1);
    }
}

void execute_command(char *command, shared_memory_t *shm) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        dup2(shm->shmid, 0);
        dup2(0, 1);
        dup2(1, 2);
        close(shm->shmid);
        execlp("sh", "sh", "-c", command, NULL);
        fprintf(stderr, "Error: could not execute command\n");
        exit(1);
    } else if (pid < 0) {
        // Error forking
        fprintf(stderr, "Error: could not fork\n");
        exit(1);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

int main() {
    shared_memory_t shm;
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;

    init_shared_memory(&shm);

    while (1) {
        printf("Enter command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        command = strtok(input_buffer, "\n");
        execute_command(command, &shm);
    }

    destroy_shared_memory(&shm);

    return 0;
}