//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 1234

struct msg_buf {
    long mtype;
    char mtext[512];
};

void *thread_func(void *arg) {
    int msgid = (int)arg;
    struct msg_buf msg;

    while (1) {
        if (msgrcv(msgid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        printf("Received message from process %ld: \"%s\"\n", msg.mtype, msg.mtext);
    }

    return NULL;
}

int main() {
    int msgid;
    pthread_t thread;

    // Create a message queue.
    if ((msgid = msgget(MSG_KEY, IPC_CREAT | 0644)) == -1) {
        perror("msgget");
        exit(1);
    }

    // Create a thread to handle incoming messages.
    if (pthread_create(&thread, NULL, thread_func, (void *)msgid) != 0) {
        perror("pthread_create");
        exit(1);
    }

    // Send a message to the message queue.
    struct msg_buf msg;
    msg.mtype = getpid();
    strcpy(msg.mtext, "Hello from process A!");
    if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Sleep for 10 seconds to give the thread time to process the message.
    sleep(10);

    // Destroy the message queue.
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    // Join the thread.
    if (pthread_join(thread, NULL) != 0) {
        perror("pthread_join");
        exit(1);
    }

    return 0;
}