//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define WORD_COUNT 5
#define PROMPT_LENGTH 200

// Function to generate a random sentence
void generateRandomSentence(char *sentence, int length) {
    const char *sample_words[] = {"the", "quick", "brown", "fox", "jumps", "over", "lazy", "dog", "cat", "chased", "mouse"};
    int word_count = sizeof(sample_words) / sizeof(sample_words[0]);
    sentence[0] = '\0'; // Initialize the string

    for (int i = 0; i < length; i++) {
        strcat(sentence, sample_words[rand() % word_count]);
        if (i < length - 1) {
            strcat(sentence, " ");
        }
    }
    strcat(sentence, "."); // Ending with a period
}

// Function to calculate typing speed
void calculateTypingSpeed(int seconds, int charactersTyped) {
    float speed = (charactersTyped / 5.0) / (seconds / 60.0); // words per minute
    printf("Your typing speed is: %.2f words per minute.\n", speed);
}

// Function to start the typing test
void startTypingTest() {
    char sentence[PROMPT_LENGTH];
    char input[BUFFER_SIZE];
    int charactersTyped = 0, seconds = 0;

    // Generate a random sentence
    generateRandomSentence(sentence, WORD_COUNT);
    printf("Type the following sentence as fast as you can:\n\n");
    printf("%s\n\n", sentence);

    // Start the timer
    time_t startTime = time(NULL);
    printf("Press ENTER to start typing...\n");
    getchar(); // Wait for the user to press ENTER

    // Capture user input
    time_t startInputTime = time(NULL);
    while (1) {
        fgets(input, BUFFER_SIZE, stdin);
        charactersTyped += strlen(input);

        // Check if the input matches the original sentence
        if (strncmp(input, sentence, strlen(sentence)) == 0) {
            break; // Exit if the sentence is matched
        } else {
            printf("Keep going! Don't stop until you write it correctly!\n");
        }
    }

    // Calculate duration of typing
    seconds = difftime(time(NULL), startInputTime);
    calculateTypingSpeed(seconds, charactersTyped);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be prompted to type a sentence.\n");
    
    char choice;
    while (1) {
        startTypingTest();

        printf("\nDo you want to try again? (y/n): ");
        choice = getchar();
        getchar(); // Consume newline character
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }

    printf("Thank you for playing! Your fingers must be tired!\n");
    return 0;
}