//Falcon2-11B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <string.h>

int main() {
    int score = 0;
    char sentence[100];
    char input[100];
    char correct[100];
    char wrong[100];
    char name[100];

    // Get the user's name
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    // Print the title
    printf("TYPING SPEED TEST - %s\n\n", name);

    // Read the sentence to type
    printf("Enter a sentence to type: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Initialize variables
    char correct_char;
    int correct_count = 0;
    int wrong_count = 0;

    // Prompt user to type the sentence
    printf("%s\n", sentence);
    printf("Type the sentence below:\n");

    // Read user input
    fgets(input, sizeof(input), stdin);

    // Compare user input with the correct sentence
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == sentence[i]) {
            correct_char = input[i];
            correct_count++;
        } else {
            wrong_count++;
        }
    }

    // Print the results
    printf("You typed %d correct characters and %d wrong characters.\n", correct_count, wrong_count);
    printf("Your score is %d/%d.\n", correct_count, wrong_count + correct_count);

    return 0;
}