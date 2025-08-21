//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define TAG_SIZE 5
#define NUM_TAGS 10

typedef struct Tag {
    char tag[TAG_SIZE];
    size_t size;
    struct Tag *next;
} Tag;

Tag *tag_heap = NULL;
size_t tag_heap_size = 0;

void tag_init() {
    tag_heap = malloc(NUM_TAGS * sizeof(Tag));
    if (tag_heap == NULL) {
        fprintf(stderr, "Failed to allocate tag heap!\n");
        exit(EXIT_FAILURE);
    }
    memset(tag_heap, 0, NUM_TAGS * sizeof(Tag));
    tag_heap_size = NUM_TAGS;
}

Tag *tag_get(const char *tag_name) {
    Tag *current = tag_heap;
    for (size_t i = 0; i < tag_heap_size; i++) {
        if (strncmp(current->tag, tag_name, TAG_SIZE) == 0) {
            return current;
        }
        current++;
    }
    return NULL;
}

void tag_register(const char *tag_name, size_t size) {
    Tag *new_tag = tag_get(tag_name);
    if (new_tag == NULL) {
        new_tag = tag_heap + tag_heap_size++;
        strncpy(new_tag->tag, tag_name, TAG_SIZE);
        new_tag->size = size;
    }
}

void *my_malloc(size_t size, const char *tag_name) {
    Tag *tag = tag_get(tag_name);
    if (tag == NULL) {
        tag_register(tag_name, size);
        tag = tag_get(tag_name);
    }

    void *memory = malloc(size + tag->size);
    if (memory == NULL) {
        fprintf(stderr, "Failed to allocate memory for %s tag!\n", tag_name);
        exit(EXIT_FAILURE);
    }

    memory = (char *)memory + tag->size;

    Tag *new_memory = (Tag *)((char *)memory - sizeof(Tag));
    new_memory->size = size;
    strncpy(new_memory->tag, tag_name, TAG_SIZE);
    new_memory->next = tag;

    return memory;
}

void my_free(void *memory) {
    if (memory == NULL) {
        return;
    }

    Tag *current = tag_heap;
    Tag *prev = NULL;

    while (current != NULL) {
        if (memory >= current && memory < current->next) {
            if (prev == NULL) {
                tag_heap = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
}

int main() {
    tag_init();

    int *a = my_malloc(sizeof(int), "int");
    int *b = my_malloc(sizeof(int), "int");
    char *str = my_malloc(MAX_LINE_SIZE, "string");

    *a = 42;
    *b = 13;

    strcpy(str, "This is a dynamic memory management example program!");

    printf("a: %d\n", *a);
    printf("b: %d\n", *b);
    printf("str: %s\n", str);

    my_free(str);
    my_free(b);
    my_free(a);

    return 0;
}