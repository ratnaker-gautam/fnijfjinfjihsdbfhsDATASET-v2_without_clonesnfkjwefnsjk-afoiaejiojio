//Falcon2-11B DATASET v1.0 Category: Fitness Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    int age;
    int weight;
    int height;
    int steps;
} Fitness;

void display_fitness(Fitness* f) {
    printf("Name: %s\n", f->name);
    printf("Age: %d\n", f->age);
    printf("Weight: %d\n", f->weight);
    printf("Height: %d\n", f->height);
    printf("Steps: %d\n", f->steps);
}

void set_fitness(Fitness* f, char* name, int age, int weight, int height, int steps) {
    strncpy(f->name, name, MAX_LENGTH);
    f->age = age;
    f->weight = weight;
    f->height = height;
    f->steps = steps;
}

int main() {
    Fitness f1;
    strncpy(f1.name, "John Doe", MAX_LENGTH);
    f1.age = 25;
    f1.weight = 70;
    f1.height = 180;
    f1.steps = 8000;

    display_fitness(&f1);

    Fitness f2;
    strncpy(f2.name, "Jane Smith", MAX_LENGTH);
    f2.age = 30;
    f2.weight = 60;
    f2.height = 165;
    f2.steps = 6000;

    set_fitness(&f2, "Bob Johnson", 35, 80, 185, 10000);

    display_fitness(&f2);

    return 0;
}