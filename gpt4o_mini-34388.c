//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <mqueue.h>
#include <unistd.h>
#include <time.h>

#define QUEUE_NAME "/my_queue"
#define MAX_SIZE 1024
#define MSG_STOP "exit"

typedef struct {
    int id;
    char message[MAX_SIZE];
} Message;

void* client_thread(void* arg);
void* server_thread(void* arg);

int main() {
    pthread_t serverTid;
    pthread_t clientTids[5];
    int i;

    // Create the message queue
    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, NULL);
    if (mq == (mqd_t)-1) {
        perror("Message Queue Creation Failed");
        exit(EXIT_FAILURE);
    }

    // Create server thread
    pthread_create(&serverTid, NULL, server_thread, (void*)&mq);

    // Create multiple client threads
    for (i = 0; i < 5; i++) {
        pthread_create(&clientTids[i], NULL, client_thread, (void*)(intptr_t)i);
    }

    // Wait for client threads to finish
    for (i = 0; i < 5; i++) {
        pthread_join(clientTids[i], NULL);
    }

    // Send exit message to server and wait for it to finish
    Message exitMsg = {0, MSG_STOP};
    mq_send(mq, (const char*)&exitMsg, sizeof(Message), 0);
    pthread_join(serverTid, NULL);

    // Clean up message queue
    mq_close(mq);
    mq_unlink(QUEUE_NAME);

    return 0;
}

void* client_thread(void* arg) {
    int id = (int)(intptr_t)arg;
    mqd_t mq = mq_open(QUEUE_NAME, O_RDWR);
    Message msg;

    // Simulating some work & sending messages to server
    for (int i = 0; i < 3; i++) {
        sleep(rand() % 3);
        msg.id = id;
        snprintf(msg.message, MAX_SIZE, "Client %d: Message %d", id, i + 1);
        
        if (mq_send(mq, (const char*)&msg, sizeof(Message), 0) == -1) {
            perror("Error sending message");
            pthread_exit(NULL);
        }

        printf("Client %d sent: %s\n", id, msg.message);
    }

    return NULL;
}

void* server_thread(void* arg) {
    mqd_t mq = *(mqd_t*)arg;
    Message msg;

    while (1) {
        if (mq_receive(mq, (char*)&msg, sizeof(Message), NULL) >= 0) {
            printf("Server received: %s\n", msg.message);
            if (strcmp(msg.message, MSG_STOP) == 0) {
                printf("Server shutting down.\n");
                break;
            }
            // Simulate processing time
            sleep(1);
            printf("Server processed message from Client %d\n", msg.id);
        } else {
            perror("Error receiving message");
            break;
        }
    }

    return NULL;
}