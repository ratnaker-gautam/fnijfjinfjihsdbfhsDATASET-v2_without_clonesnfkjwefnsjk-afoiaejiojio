//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// The King's Messenger: The message queue identifier
int msgId = -1;

// The Royal Scribe: The message structure
struct Message {
    long mtype;  // The message type, like a wax seal
    char mtext[1024];  // The message, written on parchment
};

int main() {
    // The King's Summons: Create the message queue
    msgId = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msgId == -1) {
        perror("Message queue creation failed!");
        return EXIT_FAILURE;
    }

    pid_t childPid = fork();  // The Royal Heir: Create a child process

    if (childPid == 0) {
        // The Young Knight's Quest: The child process
        while (1) {
            // The Royal Messenger: Receive a message from the King
            struct Message message;
            if (msgrcv(msgId, &message, sizeof(struct Message), 0, 0) == -1) {
                perror("Message reception failed!");
                return EXIT_FAILURE;
            }

            // The Squire's Announcement: Display the message
            printf("The King's decree hath been received: %s\n", message.mtext);
        }
    } else if (childPid > 0) {
        // The Wise Regent's Command: The parent process
        struct Message message;
        while (1) {
            // The Royal Scribe's Orders: Get the message from the user
            printf("Compose thy message, Sire: ");
            fgets(message.mtext, 1024, stdin);

            // The King's Dispatch: Send the message to the Young Knight
            message.mtype = 1;
            if (msgsnd(msgId, &message, sizeof(struct Message), 0) == -1) {
                perror("Message transmission failed!");
                return EXIT_FAILURE;
            }
        }
    } else {
        perror("Fork failed!");
        return EXIT_FAILURE;
    }

    // The Royal Decree: Return from both processes
    return EXIT_SUCCESS;
}