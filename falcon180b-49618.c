//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 100

typedef struct {
    char name[20];
    int age;
    bool gender;
} Person;

void* bitwise_operations(void* arg) {
    Person* person = (Person*) arg;
    int i;
    for (i = 0; i < SIZE; i++) {
        person->age ^= (i + 1);
        person->gender =!person->gender;
        printf("Name: %s, Age: %d, Gender: %s\n", person->name, person->age, person->gender? "Male" : "Female");
    }
    return NULL;
}

int main() {
    Person* people = (Person*) malloc(SIZE * sizeof(Person));
    int i;
    for (i = 0; i < SIZE; i++) {
        sprintf(people[i].name, "Person %d", i + 1);
        people[i].age = i + 1;
        people[i].gender = i % 2 == 0? true : false;
    }
    int num_threads = 4;
    pthread_t threads[num_threads];
    int rc;
    size_t stack_size = 1024 * 1024; // 1 MB
    for (i = 0; i < num_threads; i++) {
        rc = pthread_create(&threads[i], NULL, bitwise_operations, (void*) &people[i * SIZE / num_threads]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }
    for (i = 0; i < num_threads; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }
    free(people);
    return 0;
}