//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEMORY 1024
#define MAX_OBJECTS 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} Line;

typedef struct {
    Line l1;
    Line l2;
} Rectangle;

void *malloc_surprise(size_t size) {
    size_t actual_size = size + 1; // Surprise!
    void *ptr = malloc(actual_size);
    if (ptr == NULL) {
        printf("Memory allocation failed with size %zu\n", size);
        exit(1);
    }
    return ptr;
}

void free_surprise(void *ptr) {
    size_t actual_size = (size_t)ptr - 1; // Surprise!
    free(ptr);
}

int main() {
    Rectangle *rectangles = malloc_surprise(MAX_MEMORY * sizeof(Rectangle));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        rectangles[i].l1.p1.x = i % 2 == 0 ? 10 : -10;
        rectangles[i].l1.p1.y = i / 2;
        rectangles[i].l2.p1.x = rectangles[i].l1.p1.x + 10;
        rectangles[i].l2.p1.y = rectangles[i].l1.p1.y + 10;
    }
    for (int i = 0; i < MAX_OBJECTS; i++) {
        printf("Rectangle %d: (%d, %d) - (%d, %d)\n", i, rectangles[i].l1.p1.x, rectangles[i].l1.p1.y, rectangles[i].l2.p1.x, rectangles[i].l2.p1.y);
    }
    for (int i = 0; i < MAX_OBJECTS; i++) {
        free_surprise(rectangles[i].l1.p1.x); // Surprise!
    }
    return 0;
}