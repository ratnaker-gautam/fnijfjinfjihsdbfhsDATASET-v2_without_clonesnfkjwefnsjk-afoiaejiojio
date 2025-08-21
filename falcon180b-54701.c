//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILE_NAME_LENGTH 1024
#define MAX_SYNC_QUEUE_SIZE 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    char md5_hash[33];
} FileInfo;

typedef struct {
    FileInfo files[MAX_SYNC_QUEUE_SIZE];
    int front;
    int rear;
} SyncQueue;

void init_queue(SyncQueue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

bool is_empty(SyncQueue *queue) {
    return (queue->front == -1 && queue->rear == -1);
}

bool is_full(SyncQueue *queue) {
    return ((queue->rear + 1) % MAX_SYNC_QUEUE_SIZE == queue->front);
}

void enqueue(SyncQueue *queue, FileInfo file) {
    if (is_full(queue)) {
        printf("Queue is full. Cannot enqueue file %s\n", file.file_name);
        return;
    }

    if (is_empty(queue)) {
        queue->front = 0;
        queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % MAX_SYNC_QUEUE_SIZE;
    }

    queue->files[queue->rear] = file;
}

FileInfo dequeue(SyncQueue *queue) {
    if (is_empty(queue)) {
        printf("Queue is empty. Cannot dequeue file\n");
        return (FileInfo){ 0 };
    }

    FileInfo file = queue->files[queue->front];
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % MAX_SYNC_QUEUE_SIZE;
    }

    return file;
}

int main() {
    // Initialize the sync queue
    SyncQueue sync_queue;
    init_queue(&sync_queue);

    // Add files to the sync queue
    FileInfo file1 = { "file1.txt", 1024, "098f6bcd4621d373cade4e832627b4f6" };
    enqueue(&sync_queue, file1);

    FileInfo file2 = { "file2.txt", 2048, "1g2h3i4j5k6l7m8n9o0p" };
    enqueue(&sync_queue, file2);

    // Sync files
    while (!is_empty(&sync_queue)) {
        FileInfo file = dequeue(&sync_queue);
        printf("Syncing file %s (%d bytes)\n", file.file_name, file.file_size);
    }

    return 0;
}