//Falcon-180B DATASET v1.0 Category: Memory management ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000
#define BLOCK_SIZE 32

typedef struct {
    size_t size;
    int free;
} block_t;

block_t heap[MAX_SIZE/BLOCK_SIZE];

void init() {
    int i;
    for (i = 0; i < MAX_SIZE/BLOCK_SIZE; i++) {
        heap[i].size = BLOCK_SIZE;
        heap[i].free = 1;
    }
}

void *my_malloc(size_t size) {
    int i;
    block_t *p;

    if (size == 0) {
        return NULL;
    }

    for (i = 0; i < MAX_SIZE/BLOCK_SIZE; i++) {
        p = &heap[i];

        if (p->size == size && p->free == 1) {
            p->free = 0;
            return (void *)((char *)p + sizeof(block_t));
        }

        if (p->size > size) {
            p->size = size;
            return (void *)((char *)p + sizeof(block_t));
        }
    }

    return NULL;
}

void my_free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    block_t *p = (block_t *)((char *)ptr - sizeof(block_t));

    p->free = 1;
}

int main() {
    char *s1, *s2, *s3;

    init();

    s1 = (char *)my_malloc(10);
    strcpy(s1, "hello");

    s2 = (char *)my_malloc(20);
    strcpy(s2, "world");

    s3 = (char *)my_malloc(30);
    strcpy(s3, "this is a test");

    printf("s1 = %s\n", s1);
    printf("s2 = %s\n", s2);
    printf("s3 = %s\n", s3);

    my_free(s1);
    my_free(s2);
    my_free(s3);

    return 0;
}