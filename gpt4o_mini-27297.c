//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_STRING_LENGTH 255
#define TEST_DURATION 30

void clear_buffer() {
    while (getchar() != '\n') {}
}

void generate_text(char *text, int length) {
    const char *sample_text = "This is a typing speed test. Type as fast and accurately as you can!";
    int sample_length = strlen(sample_text);
    for (int i = 0; i < length; i++) {
        text[i] = sample_text[i % sample_length];
    }
    text[length] = '\0';
}

int main() {
    char text[MAX_STRING_LENGTH];
    char input[MAX_STRING_LENGTH];

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a text to type for %d seconds.\n", TEST_DURATION);
    printf("Type the following text:\n");

    int length = 100; // Length of text to generate (you can adjust)
    generate_text(text, length);
    printf("\n%s\n\n", text);
    printf("Press Enter to start...\n");
    clear_buffer();

    time_t start_time = time(NULL);
    int correct_count = 0;
    int total_count = 0;

    // Start typing
    while (1) {
        if (difftime(time(NULL), start_time) >= TEST_DURATION) {
            break; // Stop after 30 seconds
        }

        printf("Enter text (you have %d seconds left): ", TEST_DURATION - (int)difftime(time(NULL), start_time));
        fgets(input, MAX_STRING_LENGTH, stdin);
        
        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;

        // Compare input with generated text
        for (int i = 0; i < length; i++) {
            if (text[i] == input[i]) {
                correct_count++;
            }
            total_count++;
        }
    }

    printf("\nTime's up!\n");
    printf("You typed %d characters, and %d were correct.\n", total_count, correct_count);
    
    double wpm = (correct_count / 5.0) / (TEST_DURATION / 60.0); // Calculate WPM
    printf("Your typing speed is %.2lf words per minute.\n", wpm);

    return 0;
}