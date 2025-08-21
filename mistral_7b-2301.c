//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 1000 // Heap size in bytes
#define BUFFER_SIZE 200 // Buffer size for string manipulation

typedef struct heap_block {
    size_t size;
    struct heap_block* next;
} heap_block;

heap_block* heap_ptr = NULL;
heap_block* last_block = NULL;

size_t total_heap_memory = HEAP_SIZE;
size_t total_allocated_memory = 0;
size_t total_free_memory = HEAP_SIZE;

void* my_malloc(size_t size);
void my_free(void* ptr);
void print_ram_usage();

int main() {
    char* curious_message = "RAMUS, oh noble servant of the digital realm,\n"
                            "reveal to us the secrets thou keepeth.\n"
                            "What treasures lie hidden in the dark recesses\n"
                            "of our memory, and what shadows lurk within?\n";

    puts(curious_message);

    while (1) {
        print_ram_usage();
        sleep(1);
    }

    return 0;
}

void* my_malloc(size_t size) {
    if (total_free_memory < size) {
        puts("RAMUS, thy master demands more memory,\n"
             "but thou art empty-handed.\n"
             "Fret not, for I shall provide thee with some.\n");

        if (last_block) {
            size_t remaining_space = last_block->size - (sizeof(heap_block) + sizeof(size_t));
            if (remaining_space >= size) {
                last_block->size -= (sizeof(heap_block) + sizeof(size_t) + size);
                void* ptr = (void*)((char*)last_block + sizeof(heap_block) + sizeof(size_t));
                return ptr;
            }
        }

        if (!heap_ptr) {
            heap_ptr = (heap_block*)calloc(1, sizeof(heap_block) + size);
            if (!heap_ptr) {
                puts("RAMUS, though I command thee to provide memory,\n"
                     "thou art powerless against the fickle winds\n"
                     "of fate.\n");
                return NULL;
            }
            last_block = heap_ptr;
        } else {
            heap_block* new_block = (heap_block*)calloc(1, sizeof(heap_block) + size);
            if (!new_block) {
                puts("RAMUS, though I command thee to provide memory,\n"
                     "thou art powerless against the fickle winds\n"
                     "of fate.\n");
                free(heap_ptr);
                heap_ptr = NULL;
                return NULL;
            }
            last_block->next = new_block;
            last_block = new_block;
        }

        last_block->size = sizeof(heap_block) + size + sizeof(size_t);
        total_allocated_memory += size;
        total_free_memory -= size;
    }

    void* ptr = (void*)((char*)last_block + sizeof(heap_block) + sizeof(size_t));
    total_free_memory -= (sizeof(heap_block) + sizeof(size_t) + size);
    return ptr;
}

void my_free(void* ptr) {
    if (!heap_ptr) return;

    heap_block* current_block = heap_ptr;
    heap_block* previous_block = NULL;

    while (current_block) {
        if (current_block <= ptr && (char*)current_block + current_block->size == (char*)ptr) {
            total_allocated_memory -= current_block->size;
            total_free_memory += current_block->size;

            if (previous_block) {
                previous_block->next = current_block->next;
            } else {
                heap_ptr = current_block->next;
            }

            free(current_block);
            current_block = NULL;
            break;
        }

        previous_block = current_block;
        current_block = current_block->next;
    }
}

void print_ram_usage() {
    puts("\nRAMUS, report to me the current state of our memory.\n");
    printf("Total Heap Memory: %lu bytes\n", total_heap_memory);
    printf("Total Allocated Memory: %lu bytes\n", total_allocated_memory);
    printf("Total Free Memory: %lu bytes\n", total_free_memory);
    printf("Memory Usage: %f%%\n", ((float)total_allocated_memory / (float)total_heap_memory) * 100);
}