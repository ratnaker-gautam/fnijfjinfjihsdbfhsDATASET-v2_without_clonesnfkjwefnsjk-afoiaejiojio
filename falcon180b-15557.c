//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Ada Lovelace
/* Ada Lovelace Style C Typing Speed Test */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the length of the test
#define TEST_LENGTH 200

// Define the number of words to be typed
#define NUM_WORDS 10

// Define the words to be typed
char* words[] = {"Ada", "Lovelace", "Programming", "Test", "Speed", "C", "Typing", "Example", "Creative", "Compile"};

// Function to check if the typed word is correct
int check_word(char* typed, char* correct) {
    int i, j;
    for (i = 0, j = 0; i < strlen(typed) && j < strlen(correct); i++, j++) {
        if (typed[i]!= correct[j]) {
            return 0;
        }
    }
    return 1;
}

// Function to calculate the typing speed
float calculate_speed(int num_words, int num_chars, float time_taken) {
    return (float)num_words / (time_taken * num_chars);
}

int main() {
    int i, j, num_correct = 0;
    char typed_word[100];
    int num_chars = 0;
    float time_taken = 0;
    srand(time(NULL));

    // Shuffle the words
    for (i = 0; i < NUM_WORDS; i++) {
        j = rand() % NUM_WORDS;
        char* temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }

    // Start the test
    printf("Welcome to the Ada Lovelace Style C Typing Speed Test!\n");
    printf("You will be typing %d words.\n", NUM_WORDS);
    printf("Press enter to begin...\n");
    scanf("%*c");

    // Get the start time
    clock_t start_time = clock();

    // Loop through the words
    for (i = 0; i < NUM_WORDS; i++) {
        printf("Type the word: %s\n", words[i]);
        scanf("%s", typed_word);

        // Check if the typed word is correct
        if (check_word(typed_word, words[i])) {
            num_correct++;
        }

        // Calculate the number of characters typed
        num_chars += strlen(typed_word);
    }

    // Get the end time
    clock_t end_time = clock();
    time_taken = (float)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the results
    printf("You typed %d words correctly out of %d.\n", num_correct, NUM_WORDS);
    printf("Your typing speed is %.2f words per minute.\n", calculate_speed(num_correct, num_chars, time_taken));

    return 0;
}