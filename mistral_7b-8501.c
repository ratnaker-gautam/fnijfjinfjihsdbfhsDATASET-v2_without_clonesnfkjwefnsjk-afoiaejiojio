//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

#define BUFFER_SIZE 50
#define BLOCK_SIZE 100

typedef struct {
    size_t size;
    uint8_t data[BLOCK_SIZE];
    struct node *next;
} node_t;

node_t *head = NULL;
node_t *tail = NULL;
node_t *current = NULL;
uint8_t circular_buffer[BUFFER_SIZE];
uint32_t used_memory = 0;
uint32_t total_memory = 0;
uint32_t memory_blocks = 0;

void init() {
    total_memory = sizeof(circular_buffer) + BLOCK_SIZE * BUFFER_SIZE;
    memset(circular_buffer, 0, BUFFER_SIZE);
}

void display_memory_stats() {
    printf("\nUsed memory: %llu bytes\n", (unsigned long long)used_memory);
    printf("Total memory: %llu bytes\n", (unsigned long long)total_memory);
    printf("Number of allocated memory blocks: %llu\n", (unsigned long long)memory_blocks);
}

void allocate_memory(size_t size) {
    if (head == NULL) {
        head = (node_t *) malloc(sizeof(node_t) + size);
        if (head == NULL) {
            printf("Error: out of memory\n");
            return;
        }
        head->size = size;
        head->next = NULL;
        tail = head;
    } else {
        current = tail;
        while (current->next != NULL) {
            current = current->next;
        }
        size_t new_size = sizeof(node_t) + size;
        node_t *new_node = (node_t *) malloc(new_size);
        if (new_node == NULL) {
            printf("Error: out of memory\n");
            free(head);
            head = NULL;
            return;
        }
        new_node->size = size;
        new_node->next = NULL;
        tail->next = new_node;
        tail = new_node;
    }

    memory_blocks++;
    used_memory += size;

    if (sizeof(circular_buffer) + (memory_blocks - 1) * (sizeof(node_t) + BLOCK_SIZE) > total_memory) {
        printf("Error: not enough memory\n");
        free(head);
        head = NULL;
        return;
    }

    // Copy data to circular buffer
    uint32_t index = (sizeof(circular_buffer) + (memory_blocks - 1) * (sizeof(node_t) + BLOCK_SIZE)) % BUFFER_SIZE;
    memcpy(circular_buffer + index, tail->data, size);
}

int main() {
    init();

    allocate_memory(50);
    allocate_memory(200);
    allocate_memory(150);

    display_memory_stats();

    return 0;
}