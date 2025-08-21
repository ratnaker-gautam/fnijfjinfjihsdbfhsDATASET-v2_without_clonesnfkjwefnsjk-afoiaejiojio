//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_EMPLOYEES 5

typedef struct {
    int id;
    char destination;
} Bag;

typedef struct {
    int id;
    int currentBag;
} Employee;

Bag bags[NUM_BAGS];
Employee employees[NUM_EMPLOYEES];

void initializeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % 26;
    }
}

void initializeEmployees() {
    int i;
    for (i = 0; i < NUM_EMPLOYEES; i++) {
        employees[i].id = i + 1;
        employees[i].currentBag = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for %c\n", bag.id, bag.destination);
}

void printEmployee(Employee employee) {
    printf("Employee %d is currently handling bag %d\n", employee.id, employee.currentBag);
}

void handleBag(Bag bag, Employee employee) {
    printf("Employee %d has picked up bag %d\n", employee.id, bag.id);
    bag.destination = 'A' + rand() % 26;
    printf("Bag %d's destination has been changed to %c\n", bag.id, bag.destination);
    employee.currentBag = bag.id;
}

void main() {
    srand(time(NULL));
    initializeBags();
    initializeEmployees();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = 0; j < NUM_EMPLOYEES; j++) {
            if (employees[j].currentBag == -1) {
                handleBag(bags[i], employees[j]);
                break;
            }
        }
    }

    for (i = 0; i < NUM_EMPLOYEES; i++) {
        printEmployee(employees[i]);
    }
}