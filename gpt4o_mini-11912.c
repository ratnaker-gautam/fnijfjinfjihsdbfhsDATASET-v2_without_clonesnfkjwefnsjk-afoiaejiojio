//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <ctype.h>

#define MSG_SIZE 128
#define KEY 1234

struct msg_buf {
    long msg_type;
    char msg_text[MSG_SIZE];
};

void transform_msg(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        input[i] = toupper(input[i]);
    }
}

int main() {
    struct msg_buf message;
    key_t key = KEY;
    int msgid;

    // Creating message queue
    if ((msgid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent Process
        while (1) {
            printf("PARENT: Enter message: ");
            fgets(message.msg_text, MSG_SIZE, stdin);
            message.msg_text[strcspn(message.msg_text, "\n")] = 0; // Removing newline
            
            message.msg_type = 1; // Message type for child
            if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
                perror("msgsnd failed");
            }

            if (strcmp(message.msg_text, "exit") == 0) {
                break; // Exit condition
            }

            // Waiting for acknowledgment
            if (msgrcv(msgid, &message, sizeof(message.msg_text), 2, 0) == -1) {
                perror("msgrcv failed");
            }
            printf("PARENT: Acknowledgment from CHILD: %s\n", message.msg_text);
        }

        // Cleanup
        msgctl(msgid, IPC_RMID, NULL);
        printf("PARENT: Exiting...\n");
    } 
    else { // Child Process
        while (1) {
            // Waiting for a message from parent
            if (msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0) == -1) {
                perror("msgrcv failed");
            }

            if (strcmp(message.msg_text, "exit") == 0) {
                break; // Exit condition
            }

            printf("CHILD: Received message: %s\n", message.msg_text);
            transform_msg(message.msg_text); // Transform to uppercase
            message.msg_type = 2; // Message type for parent

            if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
                perror("msgsnd failed");
            }
        }
        printf("CHILD: Exiting...\n");
    }

    return 0;
}