//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Let's give our message queue a cheerful name!
#define MSGQ_NAME "HappyMail"

// We'll keep our messages short and sweet, like a friendly greeting!
#define MAX_MSG_SIZE 1024

// Let's make our message format a little sprightly!
typedef struct {
    long mtype;  // Every message has a type, let's keep it simple with a plain old long
    char mtext[MAX_MSG_SIZE];  // The actual message, let's allow up to 1024 characters of happiness
} CheerfulMessage;

int main() {
    // First, let's get a message queue ID. It's like getting a mailbox at the post office!
    key_t msgq_key = ftok(".", 1234);  // A unique key for our "HappyMail" mailbox
    int msgq_id = msgget(msgq_key, IPC_CREAT | 0666);  // Create the mailbox if it doesn't exist, and give everyone read and write permissions

    if (msgq_id == -1) {  // Oops, something went wrong!
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Now, let's send some happy messages! We'll start with a cheerful greeting.
    CheerfulMessage msg = { .mtype = 1, .mtext = "Hello there, sunshine!" };
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {  // Send the greeting!
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    // Let's keep the happiness flowing with a series of uplifting affirmations.
    msg.mtype = 2;
    snprintf(msg.mtext, MAX_MSG_SIZE, "You're amazing!");
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    snprintf(msg.mtext, MAX_MSG_SIZE, "You've got this!");
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    snprintf(msg.mtext, MAX_MSG_SIZE, "Keep smiling, it looks great on you!");
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    // Finally, let's end on a high note with a message of pure joy!
    msg.mtype = 3;
    snprintf(msg.mtext, MAX_MSG_SIZE, "Spread happiness like confetti!");
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    // Whew! We've shared the joy, now let's close our "HappyMail" mailbox.
    if (msgctl(msgq_id, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        return EXIT_FAILURE;
    }

    // And with that, our mission to spread happiness through interprocess communication is complete!
    printf("Mission accomplished: Happiness delivered!\n");
    return EXIT_SUCCESS;
}