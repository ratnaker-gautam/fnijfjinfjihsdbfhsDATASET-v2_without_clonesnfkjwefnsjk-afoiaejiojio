//Code Llama-13B DATASET v1.0 Category: Firewall ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    char *name;
    int age;
    char *gender;
} Human;

typedef struct {
    char *name;
    int age;
    char *color;
} Animal;

// Functions
void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
}

void print_human(Human *human) {
    printf("Name: %s\n", human->name);
    printf("Age: %d\n", human->age);
    printf("Gender: %s\n", human->gender);
}

void print_animal(Animal *animal) {
    printf("Name: %s\n", animal->name);
    printf("Age: %d\n", animal->age);
    printf("Color: %s\n", animal->color);
}

// Main function
int main() {
    // Declare variables
    Person person = {"John", 25};
    Human human = {"Jane", 30, "Female"};
    Animal animal = {"Dog", 5, "Brown"};

    // Call functions
    print_person(&person);
    print_human(&human);
    print_animal(&animal);

    return 0;
}