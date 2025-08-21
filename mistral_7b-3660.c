//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024
#define NUM_LINES 100000

typedef struct {
    char name[256];
    int age;
    char gender;
} Person;

void print_person(Person p) {
    printf("%s (%d years old, %c gender)\n", p.name, p.age, p.gender);
}

int main(void) {
    srand(time(NULL));

    Person people[NUM_LINES];

    for (int i = 0; i < NUM_LINES; i++) {
        strncpy(people[i].name, "Person", sizeof(people[i].name) - 1);
        people[i].age = rand() % 120;
        people[i].gender = (rand() % 2) ? 'M' : 'F';
    }

    clock_t start = clock();

    for (int i = 0; i < NUM_LINES; i++) {
        print_person(people[i]);
    }

    clock_t end = clock();
    double duration = (end - start) / CLOCKS_PER_SEC;

    printf("\nElapsed time: %.2f seconds\n", duration);

    for (int i = 0; i < NUM_LINES; i++) {
        if (i % 1000 == 0) {
            write(STDOUT_FILENO, "\rPrinted %d lines", i);
            fflush(stdout);
            usleep(100000);
        }
        free(people[i].name); // Just for benchmarking purpose
    }

    return 0;
}