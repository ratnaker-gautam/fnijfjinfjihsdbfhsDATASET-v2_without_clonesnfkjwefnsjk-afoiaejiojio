//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_OUTPUT 100

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];
    char direction = 'n'; // north

    printf("Welcome to the Adventure!\n");
    printf("You are standing in a dark forest.\n");

    while(1) {
        printf("What do you want to do? (n/s/e/w): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove trailing newline

        if (strcmp(input, "n") == 0) {
            direction = 'n';
            printf("You move north.\n");
        } else if (strcmp(input, "s") == 0) {
            direction ='s';
            printf("You move south.\n");
        } else if (strcmp(input, "e") == 0) {
            direction = 'e';
            printf("You move east.\n");
        } else if (strcmp(input, "w") == 0) {
            direction = 'w';
            printf("You move west.\n");
        } else {
            printf("Invalid direction. Try again.\n");
        }

        if (direction == 'n') {
            printf("You are in a dark forest.\n");
        } else if (direction =='s') {
            printf("You are in a dark forest.\n");
        } else if (direction == 'e') {
            printf("You are in a dark forest.\n");
        } else if (direction == 'w') {
            printf("You are in a dark forest.\n");
        } else {
            printf("Invalid direction. Try again.\n");
        }

        printf("What do you want to do? (n/s/e/w): ");
        fgets(output, MAX_OUTPUT, stdin);
        output[strcspn(output, "\n")] = '\0'; // remove trailing newline

        if (strcmp(output, "q") == 0) {
            printf("Bye!\n");
            break;
        }
    }

    return 0;
}