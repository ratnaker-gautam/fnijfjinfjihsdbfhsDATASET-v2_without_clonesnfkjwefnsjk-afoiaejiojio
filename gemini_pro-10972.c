//GEMINI-pro DATASET v1.0 Category: Educational ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Custom data types and structures
typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char *name;
    int age;
    char *occupation;
} Person;

// Function prototypes
void print_point(Point point);
void print_person(Person person);
void swap_points(Point *point1, Point *point2);
void swap_persons(Person *person1, Person *person2);

// Main function
int main() {
    // Create a point
    Point point = {10, 20};

    // Print the point
    print_point(point);

    // Create a person
    Person person = {"John Doe", 30, "Software Engineer"};

    // Print the person
    print_person(person);

    // Swap the points
    swap_points(&point, &point);

    // Print the points again
    print_point(point);

    // Swap the persons
    swap_persons(&person, &person);

    // Print the persons again
    print_person(person);

    return 0;
}

// Function definitions
void print_point(Point point) {
    printf("Point: (%d, %d)\n", point.x, point.y);
}

void print_person(Person person) {
    printf("Person: %s, %d, %s\n", person.name, person.age, person.occupation);
}

void swap_points(Point *point1, Point *point2) {
    Point temp = *point1;
    *point1 = *point2;
    *point2 = temp;
}

void swap_persons(Person *person1, Person *person2) {
    Person temp = *person1;
    *person1 = *person2;
    *person2 = temp;
}