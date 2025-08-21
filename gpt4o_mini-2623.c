//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <mqueue.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <signal.h>

#define QUEUE_NAME "/my_message_queue"
#define MAX_SIZE 256
#define MSG_STOP "exit"

void cleanup_queue() {
    mq_unlink(QUEUE_NAME);
}

void handle_signal(int sig) {
    cleanup_queue();
    exit(0);
}

int main() {
    signal(SIGINT, handle_signal);
    
    // Create the message queue
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_SIZE;
    attr.mq_curmsgs = 0;

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("Message queue creation failed");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_SIZE];
    while (1) {
        printf("Enter your message (type 'exit' to quit): ");
        fgets(buffer, MAX_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character

        if (mq_send(mq, buffer, MAX_SIZE, 0) == -1) {
            perror("Message send failed");
            continue;
        }

        if (strcmp(buffer, MSG_STOP) == 0) {
            printf("Exiting sender process.\n");
            break;
        }
    }

    cleanup_queue();
    mq_close(mq);
    return 0;
}