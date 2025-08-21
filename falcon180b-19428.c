//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10

// Message queue
#define MSG_QUEUE_KEY 1234
#define MSG_SIZE 100

struct msg_buffer {
    long mtype;
    char mtext[MSG_SIZE];
};

// Semaphore
#define SEM_KEY 5678
#define SEM_VALUE 0

int main() {
    int msgid, semid;
    struct msg_buffer msg;
    char input[MSG_SIZE];
    int client_id;

    // Create message queue
    msgid = msgget(MSG_QUEUE_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        printf("Error creating message queue.\n");
        exit(1);
    }

    // Create semaphore
    semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        printf("Error creating semaphore.\n");
        exit(1);
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (fork() == 0) {
            // Child process
            client_id = i + 1;
            while (TRUE) {
                memset(input, 0, MSG_SIZE);
                fgets(input, MSG_SIZE, stdin);
                sprintf(msg.mtext, "Client %d: %s", client_id, input);
                msg.mtype = client_id;
                if (msgsnd(msgid, &msg, MSG_SIZE, 0) == -1) {
                    printf("Error sending message.\n");
                    exit(1);
                }
            }
        }
    }

    // Server process
    while (TRUE) {
        if (msgrcv(msgid, &msg, MSG_SIZE, client_id, 0) == -1) {
            printf("Error receiving message.\n");
            exit(1);
        }
        printf("Message from client %d: %s\n", msg.mtype, msg.mtext);
    }

    return 0;
}