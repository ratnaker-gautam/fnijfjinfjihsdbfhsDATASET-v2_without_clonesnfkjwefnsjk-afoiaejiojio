//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// A custom message structure to store data
typedef struct {
    long mtype; // Message type
    int data;  // Data to be sent
} message_t;

// Function to send a message to a queue
int send_message(int msqid, long mtype, int data) {
    message_t msg;
    msg.mtype = mtype;
    msg.data = data;
    return msgsnd(msqid, &msg, sizeof(message_t) - sizeof(long), 0);
}

// Function to receive a message from a queue
int receive_message(int msqid, long mtype, int *data) {
    message_t msg;
    msgrcv(msqid, &msg, sizeof(message_t) - sizeof(long), mtype, 0);
    *data = msg.data;
    return 0;
}

// Function to recursively communicate between processes using message queues
int communicate(int msqid, long mtype, int data, int depth) {
    int status;
    
    // Send the message to the queue
    status = send_message(msqid, mtype, data);
    if (status < 0) {
        perror("msgsnd");
        return -1;
    }
    
    // Receive the response from the queue
    status = receive_message(msqid, mtype, &data);
    if (status < 0) {
        perror("msgrcv");
        return -1;
    }
    
    // Print the received data
    printf("Received data: %d\n", data);
    
    // Recursively call the function if the depth is greater than 0
    if (depth > 0) {
        status = communicate(msqid, mtype, data, depth - 1);
        if (status < 0) {
            return -1;
        }
    }
    
    return 0;
}

int main() {
    // Get the message queue ID
    int msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msqid < 0) {
        perror("msgget");
        return -1;
    }
    
    // Create a child process
    int pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }
    
    // Child process
    if (pid == 0) {
        // Communicate recursively with the parent process
        int status = communicate(msqid, 1, 42, 5);
        if (status < 0) {
            return -1;
        }
        
        // Exit the child process
        exit(0);
    }
    
    // Parent process
    else {
        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);
        
        // Delete the message queue
        msgctl(msqid, IPC_RMID, NULL);
    }
    
    return 0;
}