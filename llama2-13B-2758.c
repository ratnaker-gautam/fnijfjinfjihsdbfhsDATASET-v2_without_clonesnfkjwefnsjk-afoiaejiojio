//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_ATTEMPTS 5

int main() {
    int attempt = 0;
    char name[MAX_LENGTH];
    char message[MAX_LENGTH];

    printf("Welcome to the peaceful error handling program! \n");

    while (1) {
        printf("Please enter your name: ");
        fgets(name, MAX_LENGTH, stdin);

        // Check if the input is empty
        if (strlen(name) == 0) {
            printf("Please enter a non-empty name.\n");
            continue;
        }

        // Check if the name is too long
        if (strlen(name) > MAX_LENGTH) {
            printf("Name too long, please enter a name with less than %d characters.\n", MAX_LENGTH);
            continue;
        }

        // Check if the name contains any invalid characters
        for (int i = 0; i < strlen(name); i++) {
            if (!isalnum(name[i])) {
                printf("Invalid character found in name, please enter a name with only alphabetical characters.\n");
                continue;
            }
        }

        // All validations passed, let's proceed
        break;
    }

    // Now, let's handle errors in a peaceful way
    if (attempt < MAX_ATTEMPTS) {
        printf("Oops, it looks like there was an error. But don't worry, we have %d more attempts left.\n", MAX_ATTEMPTS - attempt);
        attempt++;
    } else {
        printf("Sorry, it looks like we have reached the maximum number of attempts. Better luck next time!\n");
    }

    // Print a friendly message
    printf("Thank you for playing the peaceful error handling game! \n");

    return 0;
}