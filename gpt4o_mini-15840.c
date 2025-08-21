//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TEXT 512

struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to simulate Holmes' deductive reasoning
void solveMystery(int msg_queue) {
    struct message msg;
    
    // Just a simple mystery to solve
    printf("Holmes: The mystery we need to solve is 'Who committed the crime?'.\n");
    sleep(1);
    printf("Holmes: Let's gather some information from Watson...\n");

    // Receive a message from Watson
    msgrcv(msg_queue, &msg, sizeof(msg.text), 1, 0);
    printf("Holmes received from Watson: %s\n", msg.text);

    sleep(1);
    // Attempt to draw a conclusion from the information
    if (strstr(msg.text, "knife") != NULL) {
        printf("Holmes: Aha! The presence of a knife suggests a crime of passion...\n");
        strcpy(msg.text, "The butler did it!");
    } else {
        printf("Holmes: Interesting, but I need more evidence...\n");
        strcpy(msg.text, "I need more clues!");
    }

    // Send the conclusion back to Watson
    msg.msg_type = 2; 
    msgsnd(msg_queue, &msg, sizeof(msg.text), 0);
}

// Function that represents Dr. Watson gathering information
void gatherClues(int msg_queue) {
    struct message msg;
    
    sleep(1);
    printf("Watson: I have gathered some clues about the crime.\n");

    // Simulate clues collection
    strcpy(msg.text, "I found a bloody knife at the scene of the crime.");
    msg.msg_type = 1;
    
    // Send clues to Holmes
    msgsnd(msg_queue, &msg, sizeof(msg.text), 0);
    printf("Watson sent to Holmes: %s\n", msg.text);
    
    // Wait for Holmes' conclusion
    msgrcv(msg_queue, &msg, sizeof(msg.text), 2, 0);
    printf("Watson received from Holmes: %s\n", msg.text);
}

int main() {
    int msg_queue;
    key_t key;

    // Generate a unique key for the message queue
    key = ftok("mystery_queue", 65);
    if (key == -1) {
        perror("ftok error");
        return 1;
    }

    // Create a message queue
    msg_queue = msgget(key, 0666 | IPC_CREAT);
    if (msg_queue == -1) {
        perror("msgget error");
        return 1;
    }

    // Fork processes for Holmes and Watson
    if (fork() == 0) { // Child process: Watson
        gatherClues(msg_queue);
        exit(0);
    } else { // Parent process: Holmes
        solveMystery(msg_queue);
        wait(NULL); // Wait for Watson's process to finish
    }

    // Clean up the message queue
    if (msgctl(msg_queue, IPC_RMID, NULL) == -1) {
        perror("msgctl error");
        return 1;
    }

    printf("Holmes: Mystery solved! Case closed!\n");
    return 0;
}