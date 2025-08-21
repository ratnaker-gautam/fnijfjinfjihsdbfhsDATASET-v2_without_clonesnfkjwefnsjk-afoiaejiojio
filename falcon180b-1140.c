//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 10000

char *heap;
int heap_size = HEAP_SIZE;
int free_list = 0;

void init() {
    heap = (char *)malloc(HEAP_SIZE);
    if (heap == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    heap[0] = '\0';
    free_list = 1;
}

void *my_malloc(int size) {
    void *ptr;
    int i;

    for (i = free_list; i < heap_size; i++) {
        if (heap[i] == '\0') {
            heap[i] = 'A';
            free_list = i + 1;
            return (void *)&heap[i];
        }
    }

    printf("Out of memory\n");
    exit(1);

    return NULL;
}

void my_free(void *ptr) {
    int index = (int)ptr - (int)heap;

    if (index < 1 || index >= heap_size) {
        printf("Invalid pointer\n");
        exit(1);
    }

    heap[index] = '\0';
    free_list = index;
}

int main() {
    int i;
    char *str;

    init();

    str = (char *)my_malloc(10);
    strcpy(str, "Hello");
    printf("%s\n", str);

    str = (char *)my_malloc(20);
    strcpy(str, "World");
    printf("%s\n", str);

    for (i = 0; i < heap_size; i++) {
        if (heap[i]!= '\0') {
            printf("%c", heap[i]);
        }
    }

    my_free(str);
    my_free(str);

    return 0;
}