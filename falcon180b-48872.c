//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SIZE 1000

int shmid;
char *shmptr;

void surrealist_function(int id) {
    char *shmptr = (char*)shmat(shmid, NULL, 0);
    if(shmptr == (char*)-1) {
        printf("Surrealist Error: Shared memory attach failed.\n");
        exit(1);
    }
    printf("Surrealist Process %d attached to shared memory.\n", id);
    sleep(1);
    printf("Surrealist Process %d detached from shared memory.\n", id);
    exit(0);
}

int main() {
    int id = getpid();
    int i;
    pid_t pid;
    char *shmptr;

    shmid = shmget(IPC_PRIVATE, SIZE, IPC_CREAT|0777);
    if(shmid == -1) {
        printf("Surrealist Error: Shared memory create failed.\n");
        exit(1);
    }

    shmptr = (char*)shmat(shmid, NULL, 0);
    if(shmptr == (char*)-1) {
        printf("Surrealist Error: Shared memory attach failed.\n");
        exit(1);
    }

    printf("Surrealist Process %d attached to shared memory.\n", id);

    for(i=1; i<5; i++) {
        pid = fork();
        if(pid == 0) {
            surrealist_function(i);
        } else {
            wait(NULL);
        }
    }

    shmdt(shmptr);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}