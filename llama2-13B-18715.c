//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

int main() {
    struct person p1, p2, p3;

    // Initialize p1 with a name and age
    strcpy(p1.name, "Alice");
    p1.age = 25;

    // Initialize p2 with a name and age
    strcpy(p2.name, "Bob");
    p2.age = 30;

    // Initialize p3 with a name and age
    strcpy(p3.name, "Charlie");
    p3.age = 35;

    // Print the names and ages of p1, p2, and p3
    printf("Name: %s, Age: %d\n", p1.name, p1.age);
    printf("Name: %s, Age: %d\n", p2.name, p2.age);
    printf("Name: %s, Age: %d\n", p3.name, p3.age);

    // Add p1 and p2's ages and print the result
    p1.age += p2.age;
    printf("Sum of ages: %d\n", p1.age);

    // Print the ages in reverse order
    printf("Reverse order: %d, %d, %d\n", p3.age, p2.age, p1.age);

    // Check if the ages are in increasing order
    if (p1.age <= p2.age && p2.age <= p3.age) {
        printf("Ages are in increasing order\n");
    } else {
        printf("Ages are not in increasing order\n");
    }

    // Get the current time and print it
    time_t now = time(NULL);
    char temp[20];
    strftime(temp, sizeof(temp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("Current time: %s\n", temp);

    return 0;
}