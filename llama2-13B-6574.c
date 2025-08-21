//LLAMA2-13B DATASET v1.0 Category: Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 1000

int main() {
    srand(time(NULL));

    // Generate a random poem
    char poem[MAX_LENGTH];
    for (int i = 0; i < MAX_LENGTH; i++) {
        poem[i] = rand() % 97 + 32; // 32 is the ASCII code for space
    }

    // Generate a random number
    int number = rand() % MAX_NUMBER;

    // Print the poem and the number
    printf("A random poem:\n%s\n", poem);
    printf("A random number: %d\n", number);

    // Ask the user for input
    char user_input[MAX_LENGTH];
    printf("Now it's your turn to add a line to the poem! ");
    fgets(user_input, MAX_LENGTH, stdin);

    // Add the user's line to the poem
    char* line = strtok(user_input, "\n");
    if (line != NULL) {
        strcat(poem, line);
    }

    // Print the updated poem
    printf("Your poem is:\n%s\n", poem);

    // Check if the user's line contains the number
    int found = 0;
    for (int i = 0; i < strlen(poem); i++) {
        if (poem[i] == number) {
            found = 1;
            break;
        }
    }

    // If the user's line contains the number, print a success message
    if (found) {
        printf("You found the number in the poem! Congratulations!\n");
    } else {
        printf("Unfortunately, the number was not found in the poem.\n");
    }

    return 0;
}