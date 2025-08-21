//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

typedef struct {
    char *name;
    int age;
} Person;

void init() {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    setvbuf(stdin, NULL, _IONBF, 0);
}

void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(1);
    }
    return ptr;
}

void my_free(void *ptr) {
    free(ptr);
}

int main() {
    init();
    Person *people = my_malloc(MAX_SIZE * sizeof(Person));
    if (people == NULL) {
        return 1;
    }
    memset(people, 0, MAX_SIZE * sizeof(Person));
    int count = 0;
    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (count >= MAX_SIZE) {
            fprintf(stderr, "Error: Too many people\n");
            break;
        }
        char *name = strtok(input, ",");
        if (name == NULL) {
            continue;
        }
        people[count].name = my_malloc(strlen(name) + 1);
        if (people[count].name == NULL) {
            fprintf(stderr, "Error: Out of memory\n");
            break;
        }
        strcpy(people[count].name, name);
        char *age_str = strtok(NULL, ",");
        if (age_str == NULL) {
            fprintf(stderr, "Error: Invalid input\n");
            continue;
        }
        people[count].age = atoi(age_str);
        count++;
    }
    for (int i = 0; i < count; i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
        my_free(people[i].name);
    }
    my_free(people);
    return 0;
}