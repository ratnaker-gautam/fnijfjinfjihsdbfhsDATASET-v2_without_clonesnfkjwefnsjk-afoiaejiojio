//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct {
    int time;
    char description[100];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int size;
} MinHeap;

// Functions for MinHeap
void initHeap(MinHeap *heap) {
    heap->size = 0;
}

void swap(Event *a, Event *b) {
    Event temp = *a;
    *a = *b;
    *b = temp;
}

void insertEvent(MinHeap *heap, Event event) {
    if (heap->size < MAX_EVENTS) {
        heap->events[heap->size] = event;
        int i = heap->size;
        heap->size++;

        // Bubble up
        while (i > 0 && heap->events[i].time < heap->events[(i - 1) / 2].time) {
            swap(&heap->events[i], &heap->events[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
}

Event extractMin(MinHeap *heap) {
    if (heap->size == 0) {
        fprintf(stderr, "Heap is empty!\n");
        exit(EXIT_FAILURE);
    }
    Event minEvent = heap->events[0];
    heap->events[0] = heap->events[--heap->size];

    // Bubble down
    int i = 0;
    while (2 * i + 1 < heap->size) {
        int smallest = 2 * i + 1;
        if (smallest + 1 < heap->size && heap->events[smallest + 1].time < heap->events[smallest].time) {
            smallest++;
        }
        if (heap->events[i].time < heap->events[smallest].time) {
            break;
        }
        swap(&heap->events[i], &heap->events[smallest]);
        i = smallest;
    }
    return minEvent;
}

void printEvents(MinHeap *heap) {
    while (heap->size > 0) {
        Event e = extractMin(heap);
        printf("At time %d, %s\n", e.time, e.description);
    }
}

int main() {
    MinHeap eventHeap;
    initHeap(&eventHeap);

    Event events[] = {
        {1, "Romeo meets Juliet at the Capulet's ball."},
        {2, "Romeo and Juliet vow their love."},
        {3, "Tybalt challenges Romeo."},
        {4, "Romeo slays Tybalt."},
        {5, "Juliet learns of Tybalt's death."},
        {6, "Romeo is banished from Verona."},
        {7, "Juliet fakes her death."},
        {8, "Romeo finds Juliet's lifeless body."},
        {9, "Romeo drinks poison."},
        {10, "Juliet awakens and sees Romeo dead."},
        {11, "Juliet kills herself."}
    };

    // Inserting events into the heap
    for (int i = 0; i < sizeof(events) / sizeof(events[0]); i++) {
        insertEvent(&eventHeap, events[i]);
    }

    printf("The tragic timeline of Romeo and Juliet unfolds as follows:\n");
    printEvents(&eventHeap);

    return 0;
}