//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/sem.h>

#define TRUE 1
#define FALSE 0
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define SEM_KEY 0x1234
#define SHM_KEY 0x5678
#define MSG_KEY 0x9ABC

int main(int argc, char *argv[]) {
    int shmid, semid, msgid;
    char *shmaddr;
    int *shmptr;
    struct {
        int client_id;
        int status;
    } clients[MAX_CLIENTS];
    int num_clients = 0;
    int i;

    // Create shared memory segment
    shmid = shmget(SHM_KEY, BUFFER_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }
    shmaddr = shmat(shmid, NULL, 0);
    if (shmaddr == (void *) -1) {
        perror("shmat");
        exit(1);
    }
    shmptr = (int *) shmaddr;

    // Create semaphore
    semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }
    if (semctl(semid, 0, SETVAL, 0) == -1) {
        perror("semctl");
        exit(1);
    }

    // Create message queue
    msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i].client_id = i + 1;
        clients[i].status = FALSE;
    }

    while (TRUE) {
        if (num_clients == MAX_CLIENTS) {
            printf("Server is full. Please try again later.\n");
        } else {
            printf("Client %d connected.\n", num_clients + 1);
            clients[num_clients].status = TRUE;
            num_clients++;
        }
    }

    return 0;
}