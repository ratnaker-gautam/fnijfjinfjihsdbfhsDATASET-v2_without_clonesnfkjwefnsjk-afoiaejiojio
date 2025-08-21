//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>

#define QUEUE_SIZE 100
#define QUEUE_FILE "/queue.dat"

typedef struct {
    char name[32];
    int data;
} queue_item;

typedef struct {
    queue_item items[QUEUE_SIZE];
    int head;
    int tail;
    int count;
} queue;

queue* queue_create() {
    queue* q = (queue*) mmap(NULL, sizeof(queue), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (q == MAP_FAILED) {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }
    memset(q, 0, sizeof(queue));
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    return q;
}

int queue_is_full(queue* q) {
    return (q->count == QUEUE_SIZE);
}

int queue_is_empty(queue* q) {
    return (q->count == 0);
}

void queue_push(queue* q, char* name, int data) {
    if (queue_is_full(q)) {
        fprintf(stderr, "Queue is full\n");
        return;
    }
    queue_item* item = &q->items[q->tail];
    strcpy(item->name, name);
    item->data = data;
    q->tail = (q->tail + 1) % QUEUE_SIZE;
    q->count++;
}

queue_item queue_pop(queue* q) {
    if (queue_is_empty(q)) {
        fprintf(stderr, "Queue is empty\n");
        queue_item empty;
        empty.data = -1;
        return empty;
    }
    queue_item item = q->items[q->head];
    q->head = (q->head + 1) % QUEUE_SIZE;
    q->count--;
    return item;
}

int main() {
    queue* q = queue_create();

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[32];
        sprintf(name, "Person %d", i);
        int data = rand() % 100;
        queue_push(q, name, data);
        printf("Pushed %s with data %d\n", name, data);
    }

    for (int i = 0; i < 5; i++) {
        queue_item item = queue_pop(q);
        printf("Popped %s with data %d\n", item.name, item.data);
    }

    queue_destroy(q);

    return 0;
}

void queue_destroy(queue* q) {
    munmap(q, sizeof(queue));
}