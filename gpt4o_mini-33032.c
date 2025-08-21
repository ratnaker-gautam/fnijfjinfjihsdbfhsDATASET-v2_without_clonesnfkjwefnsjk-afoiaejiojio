//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_STRING_LENGTH 256
#define NUM_TESTS 5

// Sample text for typing test
const char* testStrings[NUM_TESTS] = {
    "The quick brown fox jumps over the lazy dog.",
    "Programming is like writing a book, except when you miss a comma, the whole thing becomes a disaster.",
    "In a world where everyone is a copy, originality is the greatest rebellion.",
    "The only limit to our realization of tomorrow will be our doubts of today.",
    "Success is not final, failure is not fatal: It is the courage to continue that counts."
};

// Function to get the current time in milliseconds
long current_time_millis() {
    struct timeval te;
    gettimeofday(&te, NULL); // get current time
    long milliseconds = te.tv_sec * 1000LL + te.tv_usec / 1000; // calculate milliseconds
    return milliseconds;
}

// Function to run a typing speed test
void typing_speed_test(int test_index) {
    char user_input[MAX_STRING_LENGTH];
    printf("Typing Test %d:\n", test_index + 1);
    printf("Type the following text:\n\n");
    printf("\"%s\"\n\n", testStrings[test_index]);
    printf("Start typing (press ENTER when done)...\n");

    long start_time = current_time_millis();
    
    // Read user input
    fgets(user_input, sizeof(user_input), stdin);
    long end_time = current_time_millis();

    // Calculate result
    long time_taken = end_time - start_time; // time in milliseconds
    int user_length = strlen(user_input);
    if (user_input[user_length - 1] == '\n') {
        user_input[user_length - 1] = '\0'; // Remove newline for accurate comparison
    }

    int correct_chars = 0;
    for (int i = 0; i < user_length && i < strlen(testStrings[test_index]); ++i) {
        if (user_input[i] == testStrings[test_index][i]) {
            correct_chars++;
        }
    }

    // Calculate typing speed: words per minute
    int words_typed = user_length / 5; // 5 characters per word (standard approximation)
    double minutes_taken = (double)time_taken / 60000; // Convert milliseconds to minutes
    double wpm = words_typed / minutes_taken;

    printf("\n--- Results ---\n");
    printf("Time taken: %ld milliseconds\n", time_taken);
    printf("Correct characters: %d out of %ld\n", correct_chars, strlen(testStrings[test_index]));
    printf("Typing speed: %.2f words per minute\n", wpm);
    printf("----------------\n\n");
}

// Main function to handle multiple typing speed tests
int main() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will complete %d typing tests.\n", NUM_TESTS);
    printf("Press ENTER to begin...\n");
    getchar(); // Wait for user to press ENTER

    for (int i = 0; i < NUM_TESTS; i++) {
        typing_speed_test(i);
        printf("Press ENTER for the next test...\n");
        getchar(); // Wait for user to press ENTER
    }

    printf("Thank you for participating in the typing test!\n");
    return 0;
}