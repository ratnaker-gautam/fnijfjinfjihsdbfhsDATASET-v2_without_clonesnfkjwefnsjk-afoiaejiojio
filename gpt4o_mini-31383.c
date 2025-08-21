//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LEN 512
#define NUM_PHRASES 5

void clear_buffer() {
    while (getchar() != '\n');
}

void print_welcome() {
    printf("=================================\n");
    printf("         Typing Speed Test       \n");
    printf("=================================\n");
    printf("Type the following phrases as quickly as possible.\n");
    printf("Press Enter when you're ready!\n");
    clear_buffer();
}

void load_phrases(char phrases[NUM_PHRASES][MAX_LEN]) {
    strcpy(phrases[0], "The quick brown fox jumps over the lazy dog.");
    strcpy(phrases[1], "A journey of a thousand miles begins with a single step.");
    strcpy(phrases[2], "To be or not to be, that is the question.");
    strcpy(phrases[3], "In the end, we will remember not the words of our enemies, but the silence of our friends.");
    strcpy(phrases[4], "Life is what happens when you're busy making other plans.");
}

void display_phrase(const char *phrase) {
    printf("\nType this:\n");
    printf("\"%s\"\n", phrase);
}

int calculate_wpm(int time_elapsed, int words) {
    return (words * 60) / time_elapsed;
}

void start_typing_test(char phrases[NUM_PHRASES][MAX_LEN]) {
    srand(time(NULL));
    int random_index = rand() % NUM_PHRASES;
    const char *test_phrase = phrases[random_index];

    display_phrase(test_phrase);
    
    char user_input[MAX_LEN];
    time_t start_time, end_time;

    time(&start_time);
    printf("Start typing now:\n");
    fgets(user_input, MAX_LEN, stdin);
    time(&end_time);

    // Removing the newline character from fgets
    user_input[strcspn(user_input, "\n")] = 0;

    // Calculate words typed
    int words_typed = 0;
    char *token = strtok(user_input, " ");
    while (token) {
        words_typed++;
        token = strtok(NULL, " ");
    }

    // Calculate time taken in seconds
    int time_taken = difftime(end_time, start_time);
    if (time_taken == 0) time_taken = 1; // Prevent division by zero

    int wpm = calculate_wpm(time_taken, words_typed);

    printf("\nYour typing speed: %d words per minute.\n", wpm);

    if (strcmp(user_input, test_phrase) == 0) {
        printf("Congratulations! You typed the phrase correctly!\n");
    } else {
        printf("Oops! You made some mistakes. Try again!\n");
        printf("Typed: \"%s\"\nExpected: \"%s\"\n", user_input, test_phrase);
    }
}

int main() {
    char phrases[NUM_PHRASES][MAX_LEN];
    load_phrases(phrases);
    print_welcome();
    
    // Wait for the user to indicate they're ready
    getchar();
    start_typing_test(phrases);

    return 0;
}