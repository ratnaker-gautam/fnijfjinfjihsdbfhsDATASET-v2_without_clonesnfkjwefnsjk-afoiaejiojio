//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100

// Structure for message queue
struct msgbuf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
};

// Function to create message queue
int create_queue(key_t key) {
    int msqid;
    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        printf("Error creating message queue.\n");
        exit(1);
    }
    return msqid;
}

// Function to send message
void send_message(int msqid, int msg_type, char *msg) {
    struct msgbuf msgbuf;
    msgbuf.mtype = msg_type;
    strcpy(msgbuf.mtext, msg);
    msgsnd(msqid, &msgbuf, strlen(msg) + 1, 0);
}

// Function to receive message
char *receive_message(int msqid, int *msg_type) {
    struct msgbuf msgbuf;
    char *msg;
    int msg_size;
    msgrcv(msqid, &msgbuf, MAX_MSG_SIZE, *msg_type, 0);
    msg = msgbuf.mtext;
    msg_size = strlen(msg);
    return msg;
}

// Function to handle child process
void handle_child(int msqid) {
    char msg[MAX_MSG_SIZE];
    while (1) {
        memset(msg, 0, MAX_MSG_SIZE);
        receive_message(msqid, &msg[0]);
        printf("Child received message: %s\n", msg);
    }
}

int main() {
    key_t key;
    int msqid;
    pid_t pid;

    // Generate unique key
    key = ftok(".", 65);

    // Create message queue
    msqid = create_queue(key);

    // Fork child process
    pid = fork();
    if (pid == -1) {
        printf("Error forking child process.\n");
        exit(1);
    } else if (pid == 0) {
        // Child process
        handle_child(msqid);
    } else {
        // Parent process
        send_message(msqid, 1, "Hello from parent!");
        wait(NULL);
    }

    return 0;
}