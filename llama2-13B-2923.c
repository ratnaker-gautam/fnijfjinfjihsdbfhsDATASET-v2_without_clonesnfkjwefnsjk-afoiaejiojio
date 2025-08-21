//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100
#define MAX_HEIGHT 200

struct person {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
};

void greet(struct person *person) {
    printf("Hello, my name is %s and I am %d years old.\n", person->name, person->age);
}

int main() {
    struct person person = {
        "Alice",
        25,
        170.5f
    };

    srand(time(NULL));

    char day[] = "Monday";
    char month[] = "June";
    char year[] = "2022";

    // Generate a random name
    for (int i = 0; i < 5; i++) {
        person.name[i] = 'A' + (rand() % 26);
    }

    // Generate a random age
    person.age = rand() % MAX_AGE;

    // Generate a random height
    person.height = (float)rand() / RAND_MAX * MAX_HEIGHT;

    greet(&person);

    printf("Today is %s %s %d.\n", day, month, year);

    return 0;
}