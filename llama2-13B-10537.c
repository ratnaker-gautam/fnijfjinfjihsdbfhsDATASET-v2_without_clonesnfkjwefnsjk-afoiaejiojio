//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Function to get user input
int get_name(char **name) {
    int len;
    printf("Enter your name: ");
    scanf("%19s", name);
    len = strlen(*name);
    if (len > MAX_NAME_LEN) {
        printf("Name too long, try again.\n");
        return -1;
    }
    return 0;
}

// Function to validate age
int validate_age(int age) {
    if (age < 0 || age > MAX_AGE) {
        printf("Invalid age, must be between 0 and %d\n", MAX_AGE);
        return -1;
    }
    return 0;
}

int main() {
    char name[20];
    int age;

    // Get name
    if (get_name(name) == -1) {
        // Handle name input error
        printf("Failed to get name\n");
        return 1;
    }

    // Get age
    printf("Enter your age: ");
    scanf("%d", &age);
    if (validate_age(age) == -1) {
        // Handle age input error
        printf("Invalid age\n");
        return 1;
    }

    // Print name and age
    printf("Hello, %s! You are %d years old.\n", name, age);

    return 0;
}