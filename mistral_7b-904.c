//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: ephemeral
#define QUEUE_SIZE 10

typedef struct {
    int data[QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

void initQueue(CircularQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

int isFull(CircularQueue *queue) {
    return ((queue->rear + 1) % QUEUE_SIZE == queue->front);
}

int isEmpty(CircularQueue *queue) {
    return (queue->front == queue->rear);
}

void enqueue(CircularQueue *queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full!\n");
        return;
    }
    queue->data[queue->rear] = value;
    queue->rear = (queue->rear + 1) % QUEUE_SIZE;
}

int dequeue(CircularQueue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int value = queue->data[queue->front];
    queue->front = (queue->front + 1) % QUEUE_SIZE;
    return value;
}

int main() {
    CircularQueue queue;
    initQueue(&queue);

    enqueue(&queue, 5);
    enqueue(&queue, 10);
    enqueue(&queue, 15);
    enqueue(&queue, 20);

    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));

    enqueue(&queue, 25);
    enqueue(&queue, 30);

    while (!isEmpty(&queue)) {
        printf("Dequeued: %d\n", dequeue(&queue));
    }

    enqueue(&queue, 35);
    enqueue(&queue, 40);

    return 0;
}