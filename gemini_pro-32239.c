//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

#define MSG_KEY 123456L

struct my_msg_st {
    long int my_msg_type;
    char my_text[200];
};

int main() {
    int running = 1;
    int msgid;
    struct my_msg_st some_data;
    long int msg_to_receive = 0;

    // Create the message queue.
    msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Seed the random number generator.
    srand(time(0));

    // Loop until the user enters a 0.
    while (running) {
        // Generate a random number.
        int rand_num = rand() % 100;

        // Create a message.
        some_data.my_msg_type = 1;
        sprintf(some_data.my_text, "Random number: %d", rand_num);

        // Send the message to the queue.
        if (msgsnd(msgid, &some_data, sizeof(some_data.my_text), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // Print the message to the console.
        printf("Sent: %s\n", some_data.my_text);

        // Receive a message from the queue.
        if (msgrcv(msgid, &some_data, sizeof(some_data.my_text), msg_to_receive, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // Print the message to the console.
        printf("Received: %s\n", some_data.my_text);

        // Check if the user entered a 0.
        if (strcmp(some_data.my_text, "0") == 0) {
            running = 0;
        }
    }

    // Remove the message queue.
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}