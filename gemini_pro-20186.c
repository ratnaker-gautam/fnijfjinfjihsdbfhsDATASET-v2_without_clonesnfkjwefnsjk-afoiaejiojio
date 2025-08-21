//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Random word generator
char *random_word() {
    // Define a list of random words
    char *words[] = {"apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "horse", "ice cream", "juice", "kiwi", "lemon", "mango", "nut", "orange", "peach", "pear", "pineapple", "queen", "rabbit", "strawberry", "tiger", "umbrella", "violin", "watermelon", "x-ray", "yacht", "zebra"};

    // Generate a random index
    int index = rand() % (sizeof(words) / sizeof(char *));

    // Return the random word
    return words[index];
}

// Typing speed test
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Define the test parameters
    int num_words = 100;
    int time_limit = 60; // in seconds

    // Generate the test words
    char *words[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        words[i] = random_word();
    }

    // Start the timer
    time_t start_time = time(NULL);

    // Get the user input
    char input[MAX_WORDS * MAX_WORD_LENGTH];
    printf("Type the following words as quickly and accurately as possible:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
    scanf("%s", input);

    // Stop the timer
    time_t end_time = time(NULL);

    // Calculate the typing speed
    int num_correct = 0;
    for (int i = 0; i < num_words; i++) {
        if (strcmp(input + i * MAX_WORD_LENGTH, words[i]) == 0) {
            num_correct++;
        }
    }
    double typing_speed = (double)num_correct / (end_time - start_time) * 60;

    // Print the results
    printf("Your typing speed is: %.2f words per minute\n", typing_speed);
    if (typing_speed >= 60) {
        printf("Excellent!");
    } else if (typing_speed >= 40) {
        printf("Good!");
    } else if (typing_speed >= 20) {
        printf("Average!");
    } else {
        printf("Try again!");
    }

    return 0;
}