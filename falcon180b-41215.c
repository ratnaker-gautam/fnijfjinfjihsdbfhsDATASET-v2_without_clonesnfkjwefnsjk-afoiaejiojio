//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100
#define MAX_CLIENTS 10
#define SERVER_ID 0
#define CLIENT_ID 1

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message;

// Function to create message queue
int create_queue(key_t key) {
    int msg_id = msgget(key, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }
    return msg_id;
}

// Function to send message
void send_message(int msg_id, int sender_id, char* message_text) {
    message msg;
    msg.mtype = sender_id;
    strcpy(msg.mtext, message_text);
    msgsnd(msg_id, &msg, strlen(msg.mtext), 0);
}

// Function to receive message
void receive_message(int msg_id, int receiver_id) {
    message msg;
    msgrcv(msg_id, &msg, MAX_MSG_SIZE, receiver_id, 0);
    printf("Message received from %d: %s\n", msg.mtype, msg.mtext);
}

int main() {
    // Create message queue
    key_t key = ftok(".", 'a');
    int msg_id = create_queue(key);

    // Fork child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        int client_id = getpid();
        send_message(msg_id, client_id, "Hello from client!");
        receive_message(msg_id, client_id);
        exit(0);
    } else if (pid < 0) {
        // Error forking process
        printf("Error forking process\n");
        exit(1);
    }

    // Parent process
    int server_id = getpid();
    send_message(msg_id, server_id, "Hello from server!");
    receive_message(msg_id, server_id);
    wait(NULL);

    return 0;
}