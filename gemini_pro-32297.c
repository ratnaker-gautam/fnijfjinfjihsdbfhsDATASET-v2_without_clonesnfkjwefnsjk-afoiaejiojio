//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/msg.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_MESSAGE_SIZE 256

struct message_buffer {
    long mtype;
    char mtext[MAX_MESSAGE_SIZE];
};

pthread_t threads[NUM_THREADS];
int msgid;
key_t key;
struct message_buffer message;

void *thread_function(void *arg) {
    while (1) {
        if (msgrcv(msgid, &message, sizeof(message), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }
        printf("Received message: %s\n", message.mtext);
    }
}

int main(int argc, char *argv[]) {
    key = ftok(".", 'A');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_function, NULL) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }
    while (1) {
        printf("Enter a message: ");
        fgets(message.mtext, MAX_MESSAGE_SIZE, stdin);
        message.mtype = 1;
        if (msgsnd(msgid, &message, sizeof(message), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
    }
    return 0;
}