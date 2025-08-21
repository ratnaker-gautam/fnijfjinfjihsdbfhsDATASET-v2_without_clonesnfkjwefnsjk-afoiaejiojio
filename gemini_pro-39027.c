//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: paranoid
#include <stdio.h> 
#include <stdlib.h> 
#include <time.h>
#include <string.h>

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Define the words
    char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    
    // Get the length of the words array
    int num_words = sizeof(words) / sizeof(char *);

    // Get the length of the longest word
    int max_word_length = 0;
    for (int i = 0; i < num_words; i++) {
        if (strlen(words[i]) > max_word_length) {
            max_word_length = strlen(words[i]);
        }
    }

    // Allocate memory for the test string
    char *test_string = malloc(max_word_length * num_words + 1);
    if (test_string == NULL) {
        fprintf(stderr, "Error: could not allocate memory for test string\n");
        exit(1);
    }

    // Generate the test string
    for (int i = 0; i < num_words; i++) {
        strcat(test_string, words[i]);
        strcat(test_string, " ");
    }

    // Print the test string
    printf("%s\n", test_string);

    // Start the timer
    clock_t start_time = clock();

    // Get the user's input
    char input[max_word_length * num_words + 1];
    fgets(input, sizeof(input), stdin);

    // Stop the timer
    clock_t end_time = clock();

    // Calculate the user's typing speed
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    double typing_speed = (double)(strlen(input) - 1) / time_taken;

    // Print the user's typing speed
    printf("Your typing speed is %f words per minute\n", typing_speed);

    // Free the memory allocated for the test string
    free(test_string);

    return 0;
}