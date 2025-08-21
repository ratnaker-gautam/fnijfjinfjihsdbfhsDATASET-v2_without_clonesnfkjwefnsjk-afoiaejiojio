//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 0x1234

typedef struct {
    long mtype;
    char mtext[100];
} message_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int msgid;

void *reader(void *arg) {
    message_t msg;

    while (1) {
        pthread_mutex_lock(&mutex);
        msgrcv(msgid, &msg, sizeof(message_t) - sizeof(long), 0, 0);
        printf("Received message: %s\n", msg.mtext);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t thread1, thread2;
    message_t msg;

    msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    pthread_create(&thread1, NULL, reader, NULL);
    pthread_create(&thread2, NULL, reader, NULL);

    for (i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);
        sprintf(msg.mtext, "Hello from thread %d", i);
        msgsnd(msgid, &msg, sizeof(message_t) - sizeof(long), 0);
        pthread_mutex_unlock(&mutex);
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}