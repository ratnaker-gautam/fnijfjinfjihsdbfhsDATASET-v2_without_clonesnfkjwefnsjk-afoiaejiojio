//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <errno.h>
#include <string.h>

#define SEM_NAME "/my_sem"
#define SHM_NAME "/my_shm"
#define SHM_SIZE 1024

int semid;
int shmid;

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int id;
    int count = 0;
    char *shm;

    semid = semget(IPC_PRIVATE, 1, 0644);
    if (semid == -1)
        error("Semget failed");

    shmid = shmget(IPC_PRIVATE, SHM_SIZE, 0644);
    if (shmid == -1)
        error("Shmget failed");

    shm = (char *)shmat(shmid, 0, 0);
    if (shm == (char *)-1)
        error("Shmat failed");

    while (1) {
        waitpid(0, NULL, WNOHANG);
        if (count % 2 == 0) {
            sprintf(shm, "Hello from process %d\n", getpid());
            count++;
        } else {
            sprintf(shm, "World from process %d\n", getpid());
            count++;
        }
        sleep(1);
    }

    return 0;
}