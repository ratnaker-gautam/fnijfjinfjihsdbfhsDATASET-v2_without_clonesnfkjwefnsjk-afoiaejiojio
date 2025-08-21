//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <signal.h>

#define MSGSIZE 100
#define MSGBUFSIZE (MSGSIZE + sizeof(long))

struct msgbuf {
    long mtype;             // message type
    char mtext[MSGSIZE];   // message text
};

void handle_signal(int sig) {
    printf("\n[Holmes]: The game is afoot! But I must depart.");
    exit(0);
}

void detective() {
    struct msgbuf rcv_buf;

    // Create a message queue
    key_t key = ftok("detectivefile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid < 0) {
        perror("Failed to create message queue");
        exit(1);
    }

    // Main detective loop
    while (1) {
        // Receive a message
        msgrcv(msgid, &rcv_buf, MSGSIZE, 1, 0);
        printf("[Holmes]: Received message: %s\n", rcv_buf.mtext);
        if (strcmp(rcv_buf.mtext, "exit") == 0) {
            break; // If the exit command is received
        }
        printf("[Holmes]: Analyzing clue: %s\n", rcv_buf.mtext);
        printf("[Holmes]: The solution might lead to a mysterious ending!\n\n");
    }

    // Clean up
    msgctl(msgid, IPC_RMID, NULL);
}

void client(const char *clue) {
    struct msgbuf send_buf;

    // Create a message queue
    key_t key = ftok("detectivefile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid < 0) {
        perror("Failed to create message queue");
        exit(1);
    }

    // Prepare the message
    send_buf.mtype = 1;
    strncpy(send_buf.mtext, clue, MSGSIZE - 1);
    send_buf.mtext[MSGSIZE - 1] = '\0'; // Null-terminate

    // Send the message
    msgsnd(msgid, &send_buf, MSGSIZE, 0);
    printf("[Watson]: Sent clue: %s\n", clue);
}

int main() {
    signal(SIGINT, handle_signal); // Set up signal handler

    if (fork() == 0) {
        pause(); // Let Sherlock take the lead in analyzing messages
        detective();
    } else {
        // Give Holmes time to set up
        sleep(1);

        // Simulated clues
        char *clues[] = {
            "The footprints lead to Baker Street.",
            "A blood-stained handkerchief was found.",
            "John Doe's alibi is suspicious.",
            "Exit"
        };

        for (int i = 0; i < 4; i++) {
            client(clues[i]);
            sleep(1);
        }
    }

    return 0;
}