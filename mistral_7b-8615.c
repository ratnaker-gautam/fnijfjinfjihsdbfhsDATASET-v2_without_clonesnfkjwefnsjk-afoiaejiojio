//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100

typedef struct {
    int front;
    int rear;
    char data[MAX_QUEUE_SIZE][50];
} MyQueue;

void initializeQueue(MyQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

int isFullQueue(MyQueue *queue) {
    return ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front);
}

int isEmptyQueue(MyQueue *queue) {
    return (queue->front == queue->rear);
}

void enqueue(MyQueue *queue, char *str) {
    if (isFullQueue(queue)) {
        printf("Love, I'm sorry but the queue is full.\n");
        return;
    }

    strcpy(queue->data[queue->rear], str);
    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
}

char *dequeue(MyQueue *queue) {
    if (isEmptyQueue(queue)) {
        printf("Love, the queue is empty. Can't take out anything.\n");
        return NULL;
    }

    int tempFront = queue->front;
    char *str = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;

    return str;
}

int main() {
    MyQueue queue;
    initializeQueue(&queue);

    printf("Love, I've created a queue just for you.\n");

    while (1) {
        char input[50];
        printf("Love, please enter a message to send: ");
        fgets(input, sizeof(input), stdin);

        if (strchr(input, '\n') != NULL) {
            input[strcspn(input, "\n")] = '\0';
        }

        enqueue(&queue, input);

        printf("Love, the message has been sent.\n");

        char *receivedMessage = dequeue(&queue);

        if (receivedMessage != NULL) {
            printf("Love, I've received a message from you: %s\n", receivedMessage);
        }
    }

    return 0;
}