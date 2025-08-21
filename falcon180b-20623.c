//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define KEY 0x1234
#define SIZE 1024

int main(int argc, char *argv[]) {
    int shmid, fd;
    char *shmptr;
    pid_t pid;
    int status;

    if ((shmid = shmget(KEY, SIZE, IPC_CREAT | 0644)) < 0) {
        perror("shmget");
        exit(1);
    }

    if ((shmptr = shmat(shmid, NULL, 0)) == (char *) -1) {
        perror("shmat");
        exit(1);
    }

    if ((fd = open("data.txt", O_RDWR)) < 0) {
        perror("open");
        exit(1);
    }

    if (fork() == 0) {
        dup2(fd, 0);
        dup2(fd, 1);
        close(fd);
        execlp("cat", "cat", NULL);
        exit(0);
    }

    close(fd);
    wait(&status);

    if (fork() == 0) {
        dup2(shmid, 0);
        close(shmid);
        execlp("wc", "wc", "-l", NULL);
        exit(0);
    }

    close(shmid);
    wait(&status);

    return 0;
}