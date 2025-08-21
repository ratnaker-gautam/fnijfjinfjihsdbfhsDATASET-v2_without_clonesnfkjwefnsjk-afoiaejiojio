//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[20];
    int age;
    Point pos;
} Person;

void print_person(Person p) {
    printf("Name: %s, Age: %d, Position: (%d, %d)\n", p.name, p.age, p.pos.x, p.pos.y);
}

void randomize_person(Person *p) {
    p->age = rand() % 100 + 1;
    p->pos.x = rand() % 20 - 10;
    p->pos.y = rand() % 20 - 10;
}

int main() {
    srand(time(NULL));
    Person people[3];

    for (int i = 0; i < 3; i++) {
        randomize_person(&people[i]);
        print_person(people[i]);
    }

    int sum = 0;
    int numbers[5];

    for (int i = 0; i < 5; i++) {
        numbers[i] = rand() % 100;
        sum += numbers[i];
    }

    printf("Sum of 5 random numbers: %d\n", sum);

    double pi = 3.14159265358979323846;
    double side = 10.0;

    double area = side * side * atan(1.0) * 4.0 / pi;

    printf("Area of square with side length %f: %f\n", side, area);

    return 0;
}