//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10
#define MIN_SPEED 10
#define MAX_SPEED 150

char words[MAX_WORDS][WORD_LENGTH] = {
    "the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog",
    "the", "cat", "sat", "on", "the", "mat", "the", "dog", "chased",
    "the", "cat", "up", "the", "tree", "the", "cat", "fell", "down",
    "the", "dog", "laughed", "at", "the", "cat"
};

int main() {
    int num_words = 0;
    int correct_words = 0;
    int incorrect_words = 0;
    int total_words = 0;
    int speed = 0;
    int start_time, end_time;
    char input_word[WORD_LENGTH];

    srand(time(NULL));
    num_words = rand() % MAX_WORDS + 1; // Generate random number of words to type

    printf("Welcome to the Linus Torvalds Typing Speed Test!\n");
    printf("You will be typing %d words.\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("Word %d: ", i+1);
        puts(words[i]);
        printf("Please type the word: ");
        fgets(input_word, WORD_LENGTH, stdin);
        input_word[strcspn(input_word, "\n")] = '\0'; // Remove newline character

        if (strcmp(input_word, words[i]) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        total_words++;
    }

    speed = (int)(((float)total_words / 5) * 60); // Calculate speed in WPM

    if (speed < MIN_SPEED) {
        printf("Your typing speed is below average.\n");
    } else if (speed > MAX_SPEED) {
        printf("Your typing speed is very fast!\n");
    } else {
        printf("Your typing speed is average.\n");
    }

    printf("You typed %d correct words and %d incorrect words.\n", correct_words, incorrect_words);

    return 0;
}