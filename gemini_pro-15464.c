//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MSG_KEY 0x12345678

struct msg {
    long mtype;
    char mtext[1024];
};

int main() {
    int msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        struct msg msg = {1, "Greetings from the child process"};
        if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        printf("Child process sent message\n");

        exit(0);
    } else {
        // Parent process
        struct msg msg;
        if (msgrcv(msgid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        printf("Parent process received message: %s\n", msg.mtext);

        // Wait for child process to terminate
        int status;
        wait(&status);
    }

    // Clean up
    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}