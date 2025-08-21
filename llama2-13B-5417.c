//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LENGTH];
    int age;
};

int main() {
    struct person p = {0};

    // Let's get the user's name and age
    printf("What's your name? ");
    fgets(p.name, MAX_NAME_LENGTH, stdin);
    printf("How old are you? ");
    int age = get_age();

    // Check if the name is valid
    if (strlen(p.name) > MAX_NAME_LENGTH) {
        printf("Oops, your name is too long!\n");
        return 1;
    }

    // Check if the age is valid
    if (age < 0 || age > MAX_AGE) {
        printf("Invalid age! Must be between 0 and %d\n", MAX_AGE);
        return 1;
    }

    // All good, let's print the info
    printf("Hello, %s! You are %d years old.\n", p.name, age);

    // Let's pretend there's an error and print an error message
    if (age == 0) {
        printf("Whoops, it looks like you entered an invalid age. Try again!\n");
    }

    return 0;
}

// Helper function to get the user's age
int get_age() {
    int age;
    char buff[10];

    printf("Enter your age: ");
    fgets(buff, 10, stdin);
    age = atoi(buff);

    // Check if the age is valid
    if (age < 0 || age > MAX_AGE) {
        printf("Invalid age! Must be between 0 and %d\n", MAX_AGE);
        return -1;
    }

    return age;
}