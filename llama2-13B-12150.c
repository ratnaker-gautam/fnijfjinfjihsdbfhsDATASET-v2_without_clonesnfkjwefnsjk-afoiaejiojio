//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define some constants and variables
#define MAX_NAME_LENGTH 20
#define MAX_AGE 100
#define MIN_AGE 18
#define MAX_HEIGHT 2.00
#define MIN_HEIGHT 1.50
#define MAX_WEIGHT 100.00
#define MIN_WEIGHT 50.00

// Structure to hold person information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    double height;
    double weight;
} Person;

// Function to print a lively message
void livelyMessage(const char *message) {
    printf("🎉 %s 🎊\n", message);
}

// Function to print a error message
void errorMessage(const char *message) {
    printf("😠 %s 😡\n", message);
}

// Main function
int main() {
    // Create a person object
    Person person = {
        "Alice",
        25,
        1.70,
        60.00
    };

    // Print the person information in a lively style
    livelyMessage("Hello, my name is Alice, and I am ");
    printf("25 years old, %1.2f meters tall, and weigh %1.2f kilograms!\n", person.height, person.weight);

    // Check if the person's age is within the valid range
    if (person.age < MIN_AGE || person.age > MAX_AGE) {
        errorMessage("Oops, your age is not valid!");
    }

    // Check if the person's height is within the valid range
    if (person.height < MIN_HEIGHT || person.height > MAX_HEIGHT) {
        errorMessage("Whoa, your height is not valid!");
    }

    // Check if the person's weight is within the valid range
    if (person.weight < MIN_WEIGHT || person.weight > MAX_WEIGHT) {
        errorMessage("Uh-oh, your weight is not valid!");
    }

    // Print a success message if all checks pass
    livelyMessage("Yay, your information is valid!");

    return 0;
}