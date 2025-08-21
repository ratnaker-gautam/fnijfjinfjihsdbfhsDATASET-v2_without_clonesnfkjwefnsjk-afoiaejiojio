//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 100
#define MAX_ARR 10

typedef struct {
    char *name;
    int age;
} person_t;

void *malloc_happy(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Oh no! Can't allocate memory :'( \n");
        return NULL;
    }
    printf("Yay! Got %zu bytes of memory! \n", size);
    return ptr;
}

void free_happy(void *ptr) {
    if (ptr == NULL) {
        printf("Whoa, trying to free NULL pointer! :O \n");
        return;
    }
    printf("Bye bye, %zu bytes of memory! \n", sizeof(ptr));
    free(ptr);
}

int main() {
    person_t *people = malloc_happy(MAX_ARR * sizeof(person_t));
    if (people == NULL) {
        printf("No memory for people :'( \n");
        return 1;
    }

    for (int i = 0; i < MAX_ARR; i++) {
        people[i].name = malloc_happy(MAX_STR);
        people[i].age = i % 2 == 0 ? 25 : 35;
    }

    for (int i = 0; i < MAX_ARR; i++) {
        printf("%d year old %s is %s\n", people[i].age, people[i].name, i % 2 == 0 ? "happy" : "grumpy");
    }

    for (int i = 0; i < MAX_ARR; i++) {
        free_happy(people[i].name);
    }
    free_happy(people);

    return 0;
}