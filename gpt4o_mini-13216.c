//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define SANITIZED_OUTPUT_SIZE 256

// Function prototypes
void laughAtUser();
void sanitizeInput(const char* input, char* output);
void giveFeedback(char* sanitizedInput);

int main() {
    char userInput[MAX_INPUT_SIZE];
    char sanitizedOutput[SANITIZED_OUTPUT_SIZE];

    // Opening Joke
    printf("Welcome to the User Input Sanitizer Program!\n");
    printf("Get ready to experience the softest and silliest sanitization of your inputs!\n");
    laughAtUser();

    // Get input from the user
    printf("Please enter a string (no swear words, we are sensitive here!): ");
    fgets(userInput, sizeof(userInput), stdin);
    
    // Removing the newline character that fgets captures
    userInput[strcspn(userInput, "\n")] = 0;

    // Sanitize the input
    sanitizeInput(userInput, sanitizedOutput);

    // Give feedback on sanitized input
    giveFeedback(sanitizedOutput);
    
    printf("Thank you for using our Sanitizer! The show’s over, folks!\n");
    return 0;
}

// Function implementation: Humorously laugh at the user
void laughAtUser() {
    printf("Ha ha ha! That was a good one!\n");
    printf("But, let's see if your input is also a good one!\n\n");
}

// Function implementation: Sanitizing the input
void sanitizeInput(const char* input, char* output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < SANITIZED_OUTPUT_SIZE - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            output[j++] = input[i]; // Accept alphanumeric and spaces
        } else {
            output[j++] = '_'; // Replace invalid characters with underscores
        }
    }

    output[j] = '\0'; // Null-terminate the sanitized string

    printf("Sanitization complete! Your original input was: \"%s\"\n", input);
    printf("Now it’s been transformed into: \"%s\"\n", output);
}

// Function implementation: Give feedback based on sanitized input
void giveFeedback(char* sanitizedInput) {
    if (strlen(sanitizedInput) == 0) {
        printf("Whoa! It seems you didn't type anything valid! Was that a ghost? 👻\n");
    } else if (strlen(sanitizedInput) < 5) {
        printf("That's a bit short, don't you think? Were you in a hurry? 🏃‍♂️\n");
    } else if (strlen(sanitizedInput) < 20) {
        printf("Not bad! Your input is like a snack – just the right bite! 🍪\n");
    } else {
        printf("Whoa there! That's a full course meal of an input! 🍽️ Just what are you trying to say? \n");
    }

    printf("Thanks for sharing! Let's keep it PG for the next round! 😄\n");
}