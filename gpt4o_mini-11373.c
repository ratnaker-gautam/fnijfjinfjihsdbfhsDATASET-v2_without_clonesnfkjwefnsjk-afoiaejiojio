//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TEXT 100

// Structure for message queue
struct msg_buffer {
    long msg_type;
    char text[MAX_TEXT];
};

void waiter_process(int msg_id) {
    struct msg_buffer order;

    while (1) {
        printf("Waiter: Please enter the order (type 'exit' to quit): ");
        fgets(order.text, MAX_TEXT, stdin);
        
        // Remove newline character at the end
        order.text[strcspn(order.text, "\n")] = '\0';

        if (strcmp(order.text, "exit") == 0) {
            break;
        }

        // Set message type for chef
        order.msg_type = 1;

        // Send the order to the chef
        if (msgsnd(msg_id, &order, sizeof(order.text), 0) == -1) {
            perror("Waiter failed to send order");
            exit(EXIT_FAILURE);
        }
        printf("Waiter: Order sent to the chef.\n");
        
        // Receive confirmation from chef
        if (msgrcv(msg_id, &order, sizeof(order.text), 2, 0) == -1) {
            perror("Waiter failed to receive confirmation");
            exit(EXIT_FAILURE);
        }
        printf("Waiter: Received confirmation from chef: %s\n", order.text);
    }
}

void chef_process(int msg_id) {
    struct msg_buffer order;

    while (1) {
        // Receive an order from the waiter
        if (msgrcv(msg_id, &order, sizeof(order.text), 1, 0) == -1) {
            perror("Chef failed to receive order");
            exit(EXIT_FAILURE);
        }
        
        // Check for exit condition
        if (strcmp(order.text, "exit") == 0) {
            break;
        }

        // Simulate cooking time
        printf("Chef: Preparing %s...\n", order.text);
        sleep(3); // Simulates cooking time
        
        // Send confirmation back to waiter
        order.msg_type = 2;
        snprintf(order.text, sizeof(order.text), "%s is ready!", order.text);
        if (msgsnd(msg_id, &order, sizeof(order.text), 0) == -1) {
            perror("Chef failed to send confirmation");
            exit(EXIT_FAILURE);
        }
        printf("Chef: %s\n", order.text);
    }
}

int main() {
    pid_t pid;
    int msg_id;
    key_t key = ftok("restaurant", 65);

    // Create message queue
    if ((msg_id = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("Failed to create message queue");
        exit(EXIT_FAILURE);
    }

    // Create waiter and chef processes
    pid = fork();
    
    if (pid == 0) {
        // Child process - Chef
        chef_process(msg_id);
        exit(EXIT_SUCCESS);
    } else if (pid > 0) {
        // Parent process - Waiter
        waiter_process(msg_id);
        wait(NULL); // Wait for chef process to finish
        
        // Cleanup message queue
        if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
            perror("Failed to delete message queue");
            exit(EXIT_FAILURE);
        }
    } else {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}