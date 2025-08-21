//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: surprised
#ifndef QUEUE_H
#define QUEUE_H

#define MAX_QUEUE_SIZE 100

typedef struct {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} SurpriseQueue;

void surpriseInit(SurpriseQueue* q) {
    q->front = -1;
    q->rear = -1;
    q->count = 0;
}

int surpriseIsEmpty(SurpriseQueue* q) {
    return (q->count == 0);
}

void surpriseEnqueue(SurpriseQueue* q, int value) {
    if (q->rear == MAX_QUEUE_SIZE - 1 && q->front == 0) {
        printf("Surprise! The queue is full.\n");
        return;
    }

    if (q->rear == MAX_QUEUE_SIZE - 1) {
        q->rear = -1;
    }

    if (q->front == -1) {
        q->front = 0;
    }

    q->data[++q->rear] = value;
    q->count++;
}

int surpriseDequeue(SurpriseQueue* q) {
    if (surpriseIsEmpty(q)) {
        printf("Surprise! The queue is empty.\n");
        return -1;
    }

    int value = q->data[q->front];

    q->front++;

    if (q->front >= MAX_QUEUE_SIZE) {
        q->front = 0;
    }

    q->count--;

    return value;
}

#endif

int main() {
    SurpriseQueue surpriseQueue;
    surpriseInit(&surpriseQueue);

    surpriseEnqueue(&surpriseQueue, 5);
    surpriseEnqueue(&surpriseQueue, 10);
    surpriseEnqueue(&surpriseQueue, 15);

    printf("Surprise! The front element is %d.\n", surpriseDequeue(&surpriseQueue));

    surpriseEnqueue(&surpriseQueue, 20);

    printf("Surprise! The queue now contains: ");
    for (int i = 0; i < surpriseQueue.count; i++) {
        printf("%d ", surpriseQueue.data[surpriseQueue.front]);
        surpriseDequeue(&surpriseQueue);
    }

    return 0;
}