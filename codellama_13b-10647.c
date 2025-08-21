//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: detailed
// Database simulation example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store data
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Function to print data
void printData(Person *person) {
    printf("Name: %s\nAge: %d\nHeight: %f\n", person->name, person->age, person->height);
}

// Function to add data
void addData(Person *person, char *name, int age, float height) {
    strcpy(person->name, name);
    person->age = age;
    person->height = height;
}

// Function to search data
int searchData(Person *person, char *name) {
    if (strcmp(person->name, name) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to update data
void updateData(Person *person, int age, float height) {
    person->age = age;
    person->height = height;
}

// Function to delete data
void deleteData(Person *person) {
    strcpy(person->name, "");
    person->age = 0;
    person->height = 0.0;
}

// Main function
int main() {
    Person person1;
    addData(&person1, "Alice", 25, 160.0);
    printData(&person1);
    searchData(&person1, "Alice");
    updateData(&person1, 30, 170.0);
    printData(&person1);
    deleteData(&person1);
    printData(&person1);
    return 0;
}