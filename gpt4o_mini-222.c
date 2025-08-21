//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <time.h>

#define MSG_SIZE 100
#define QUEUE_KEY 1234

struct message {
    long msg_type;
    char msg_text[MSG_SIZE];
};

void create_message_queue() {
    int msg_id = msgget(QUEUE_KEY, IPC_CREAT | 0666);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }
}

void send_message(const char *text) {
    struct message msg;
    msg.msg_type = 1; 
    strncpy(msg.msg_text, text, MSG_SIZE);
    
    int msg_id = msgget(QUEUE_KEY, 0666);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }

    if (msgsnd(msg_id, &msg, sizeof(msg.msg_text), 0) == -1) {
        perror("msgsnd failed");
        exit(1);
    }
}

void receive_message() {
    struct message msg;
    int msg_id = msgget(QUEUE_KEY, 0666);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }

    if (msgrcv(msg_id, &msg, sizeof(msg.msg_text), 0, 0) == -1) {
        perror("msgrcv failed");
        exit(1);
    }

    printf("Received: %s\n", msg.msg_text);
}

void cleanup_message_queue() {
    int msg_id = msgget(QUEUE_KEY, 0666);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(1);
    }
}

int main() {
    create_message_queue();
    
    if (fork() == 0) { // Child process
        char messages[5][MSG_SIZE] = {
            "Hello from child 1!",
            "Another message from child 2!",
            "Child 3 says Hi!",
            "Child 4 here!",
            "Last message from child 5!"
        };
        for (int i = 0; i < 5; i++) {
            send_message(messages[i]);
            sleep(1); // Sleep for a second before sending the next message
        }
    } else { // Parent process
        for (int i = 0; i < 5; i++) {
            receive_message();
            sleep(2); // Sleep for 2 seconds before receiving the next message
        }
    }

    cleanup_message_queue();
    return 0;
}