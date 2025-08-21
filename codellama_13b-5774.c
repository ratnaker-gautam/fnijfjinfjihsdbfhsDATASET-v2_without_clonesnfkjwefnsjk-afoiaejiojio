//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WORDS_TO_TYPE 10
#define MAX_WORD_LEN 20
#define TIME_LIMIT 30

int main() {
    char words[WORDS_TO_TYPE][MAX_WORD_LEN];
    char input[MAX_WORD_LEN];
    int word_index = 0;
    int correct_words = 0;
    int incorrect_words = 0;
    int total_words = 0;
    int time_taken = 0;

    // Populate the words array with words to be typed
    for (int i = 0; i < WORDS_TO_TYPE; i++) {
        sprintf(words[i], "%d", i + 1);
    }

    // Shuffle the words array
    srand(time(NULL));
    for (int i = 0; i < WORDS_TO_TYPE; i++) {
        int rand_index = rand() % WORDS_TO_TYPE;
        char temp[MAX_WORD_LEN];
        strcpy(temp, words[i]);
        strcpy(words[i], words[rand_index]);
        strcpy(words[rand_index], temp);
    }

    // Start the timer
    time_t start_time = time(NULL);

    // Display the first word
    printf("%s\n", words[word_index]);

    // Read the input
    scanf("%s", input);

    // Check if the input is correct
    if (strcmp(input, words[word_index]) == 0) {
        correct_words++;
    } else {
        incorrect_words++;
    }

    // Update the word index and total words
    word_index++;
    total_words++;

    // Check if all the words have been typed
    if (word_index == WORDS_TO_TYPE) {
        // Calculate the time taken
        time_taken = time(NULL) - start_time;

        // Display the results
        printf("Total words: %d\n", total_words);
        printf("Correct words: %d\n", correct_words);
        printf("Incorrect words: %d\n", incorrect_words);
        printf("Time taken: %d seconds\n", time_taken);

        return 0;
    }

    // Display the next word
    printf("%s\n", words[word_index]);

    // Read the input
    scanf("%s", input);

    // Check if the input is correct
    if (strcmp(input, words[word_index]) == 0) {
        correct_words++;
    } else {
        incorrect_words++;
    }

    // Update the word index and total words
    word_index++;
    total_words++;

    // Repeat the process until all the words have been typed
    while (word_index < WORDS_TO_TYPE) {
        // Display the next word
        printf("%s\n", words[word_index]);

        // Read the input
        scanf("%s", input);

        // Check if the input is correct
        if (strcmp(input, words[word_index]) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        // Update the word index and total words
        word_index++;
        total_words++;
    }

    // Calculate the time taken
    time_taken = time(NULL) - start_time;

    // Display the results
    printf("Total words: %d\n", total_words);
    printf("Correct words: %d\n", correct_words);
    printf("Incorrect words: %d\n", incorrect_words);
    printf("Time taken: %d seconds\n", time_taken);

    return 0;
}