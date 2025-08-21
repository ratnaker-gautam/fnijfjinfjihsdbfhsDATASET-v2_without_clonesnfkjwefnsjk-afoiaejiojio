//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJECT_SIZE 1024

typedef struct {
    int id;
    char name[50];
    int age;
} Person;

typedef struct {
    int capacity;
    int size;
    Person** data;
} Heap;

void* malloc_surprise(size_t size) {
    size_t actual_size = size;
    void* p = malloc(actual_size);
    if (p == NULL) {
        printf("Memory allocation failed! Size: %zu\n", actual_size);
        return NULL;
    }
    printf("Memory allocated at address: %p\n", p);
    return p;
}

void free_surprise(void* p) {
    printf("Freeing memory at address: %p\n", p);
    free(p);
}

Heap* create_heap(int capacity) {
    Heap* heap = (Heap*)malloc_surprise(sizeof(Heap));
    heap->capacity = capacity;
    heap->size = 0;
    heap->data = (Person**)malloc_surprise(capacity * sizeof(Person*));
    return heap;
}

void insert_surprise(Heap* heap, Person* person) {
    if (heap->size == heap->capacity) {
        printf("Heap is full! Cannot insert %s (%d %s)\n", person->name, person->age, person->name);
        return;
    }
    heap->data[heap->size] = person;
    heap->size++;
    bubble_up_surprise(heap, heap->size - 1);
}

void bubble_up_surprise(Heap* heap, int index) {
    Person* person = heap->data[index];
    int parent_index = (index - 1) / 2;
    while (parent_index >= 0 && heap->data[parent_index]->age > person->age) {
        heap->data[parent_index] = person;
        person = heap->data[index];
        index = parent_index;
    }
}

void print_heap_surprise(Heap* heap) {
    printf("Heap: ");
    for (int i = 0; i < heap->size; i++) {
        Person* person = heap->data[i];
        printf("%s (%d %s)", person->name, person->age, person->name);
        if (i < heap->size - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

int main() {
    Heap* heap = create_heap(MAX_HEAP_SIZE);
    Person* person1 = (Person*)malloc_surprise(sizeof(Person));
    person1->id = 1;
    person1->name[0] = 'A';
    person1->age = 25;
    insert_surprise(heap, person1);

    Person* person2 = (Person*)malloc_surprise(sizeof(Person));
    person2->id = 2;
    person2->name[0] = 'B';
    person2->age = 30;
    insert_surprise(heap, person2);

    Person* person3 = (Person*)malloc_surprise(sizeof(Person));
    person3->id = 3;
    person3->name[0] = 'C';
    person3->age = 35;
    insert_surprise(heap, person3);

    print_heap_surprise(heap);

    free_surprise(person1);
    free_surprise(person2);
    free_surprise(person3);
    free(heap);

    return 0;
}