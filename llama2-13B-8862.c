//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

int main() {
    int age, name_length;
    char name[MAX_NAME_LENGTH];

    // Invasive error handling begins here!
    if (1 == 2) { // This will never be true, but we'll pretend it is for fun.
        printf("Whoa, that's not possible, dude! Exiting... \n");
        exit(1);
    }

    // Ask for the user's name and age
    printf("What's your name, man? ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name_length = strlen(name);

    // Check for invalid input
    if (name_length > MAX_NAME_LENGTH || name[0] == '\0') {
        printf("Whoa, that's not a valid name, dude! Try again... \n");
        exit(1);
    }

    // Convert the user's input to an integer
    age = atoi(name);

    // Check for invalid age input
    if (age < 0 || age > MAX_AGE) {
        printf("Whoa, that's not a valid age, dude! Try again... \n");
        exit(1);
    }

    // Invasive error handling continues here!
    if (age == 0) {
        printf("Whoa, you're not even alive, dude! Exiting... \n");
        exit(1);
    }

    // Do something with the user's name and age
    printf("Hey, %s! You're %d years old today! \n", name, age);

    // Invasive error handling ends here!
    if (age > 100) {
        printf("Whoa, you're like a centenarian, dude! That's like, so old... \n");
    }

    return 0;
}