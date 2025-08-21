//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -1000
#define MAX_VALUE 1000

int main() {
    int status = 0;
    char name[MAX_LENGTH];
    int age;
    double salary;

    // Ask for user's name, age, and salary
    printf("Hello! Please enter your name, age, and salary: ");
    fgets(name, MAX_LENGTH, stdin);
    age = atoi(name);
    salary = atof(name + strlen(name) - 1);

    // Check for invalid input
    if (age < MIN_VALUE || age > MAX_VALUE || salary < MIN_VALUE || salary > MAX_VALUE) {
        status = 1;
        printf("Error: Please enter a valid age and salary\n");
    }

    // Check for division by zero
    if (salary == 0) {
        status = 2;
        printf("Error: Division by zero detected\n");
    }

    // Check for negative salary
    if (salary < 0) {
        status = 3;
        printf("Error: Salary cannot be negative\n");
    }

    // Print the result
    if (status == 0) {
        printf("Hello, %s! You are %d years old and earn %f dollars per year.\n", name, age, salary);
    } else {
        printf("Error: %d\n", status);
    }

    return status;
}