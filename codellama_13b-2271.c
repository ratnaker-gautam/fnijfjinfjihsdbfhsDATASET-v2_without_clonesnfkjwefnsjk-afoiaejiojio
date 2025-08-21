//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
// Cyberpunk-style data structures visualization program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures for data
typedef struct {
    char name[30];
    int age;
} Person;

typedef struct {
    char name[30];
    int age;
    int score;
} Student;

typedef struct {
    char name[30];
    int age;
    int salary;
} Employee;

// Arrays for data
Person people[100];
Student students[100];
Employee employees[100];

// Function to print data
void printData() {
    for (int i = 0; i < 100; i++) {
        if (people[i].age != 0) {
            printf("Name: %s\n", people[i].name);
            printf("Age: %d\n", people[i].age);
            printf("---------------------\n");
        }
        if (students[i].age != 0) {
            printf("Name: %s\n", students[i].name);
            printf("Age: %d\n", students[i].age);
            printf("Score: %d\n", students[i].score);
            printf("---------------------\n");
        }
        if (employees[i].age != 0) {
            printf("Name: %s\n", employees[i].name);
            printf("Age: %d\n", employees[i].age);
            printf("Salary: %d\n", employees[i].salary);
            printf("---------------------\n");
        }
    }
}

// Main function
int main() {
    // Initialize data
    for (int i = 0; i < 100; i++) {
        people[i].age = 0;
        students[i].age = 0;
        employees[i].age = 0;
    }

    // Get user input
    for (int i = 0; i < 100; i++) {
        printf("Enter person %d's name: ", i + 1);
        scanf("%s", people[i].name);
        printf("Enter person %d's age: ", i + 1);
        scanf("%d", &people[i].age);
        if (people[i].age > 18) {
            printf("Enter student %d's name: ", i + 1);
            scanf("%s", students[i].name);
            printf("Enter student %d's age: ", i + 1);
            scanf("%d", &students[i].age);
            printf("Enter student %d's score: ", i + 1);
            scanf("%d", &students[i].score);
        } else {
            printf("Enter employee %d's name: ", i + 1);
            scanf("%s", employees[i].name);
            printf("Enter employee %d's age: ", i + 1);
            scanf("%d", &employees[i].age);
            printf("Enter employee %d's salary: ", i + 1);
            scanf("%d", &employees[i].salary);
        }
        printf("---------------------\n");
    }

    // Print data
    printData();

    return 0;
}