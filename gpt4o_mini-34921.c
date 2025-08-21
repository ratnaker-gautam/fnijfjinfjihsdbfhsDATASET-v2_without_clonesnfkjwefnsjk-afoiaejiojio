//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 1000
#define TIME_LIMIT 60

void display_instructions() {
    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be given a passage to type.\n");
    printf("Try to type it as fast and accurately as possible.\n");
    printf("You have %d seconds to complete the test.\n\n", TIME_LIMIT);
}

void generate_text(char *text) {
    const char *sample_text = 
        "The quick brown fox jumps over the lazy dog. "
        "Typing speed tests can measure how fast you can input text, "
        "and accuracy is just as important as speed. "
        "Practice makes perfect, so keep typing and improving. "
        "No one's born a typing master; it takes time and effort. "
        "Every keystroke counts, stay focused and keep going!";
    
    strncpy(text, sample_text, MAX_LENGTH);
}

int calculate_accuracy(const char *original, const char *typed) {
    int correct = 0;
    int total = strlen(original);

    for (int i = 0; i < total; i++) {
        if (original[i] == typed[i]) {
            correct++;
        }
    }

    return (int)(((float)correct / total) * 100);
}

void start_typing_test() {
    char original_text[MAX_LENGTH];
    char user_input[MAX_LENGTH];
    int timed_out = 0;

    generate_text(original_text);
    
    display_instructions();
    printf("Here is the text you need to type:\n");
    printf("----\n");
    printf("%s\n", original_text);
    printf("----\n");

    printf("Press Enter when you are ready to start...\n");
    getchar();

    time_t start_time = time(NULL);
    printf("Start typing:\n");

    // Using alarm for timer; clears terminal after time limit.
    alarm(TIME_LIMIT);

    while (1) {
        fgets(user_input, MAX_LENGTH, stdin);
        
        // Remove newline character
        user_input[strcspn(user_input, "\n")] = 0;

        if (strlen(user_input) >= MAX_LENGTH) {
            printf("Input too long. Please limit your input to %d characters.\n", MAX_LENGTH);
            continue;
        }

        if (timed_out) {
            printf("\nTime's up! You can no longer type.\n");
            break;
        }

        // Check for timeout
        if (difftime(time(NULL), start_time) >= TIME_LIMIT) {
            printf("\nTime's up! You can no longer type.\n");
            timed_out = 1;
            continue;
        }
        
        // Print remaining time
        printf("Time remaining: %ld seconds\n", TIME_LIMIT - (long)(difftime(time(NULL), start_time)));

        printf("Continue typing (Press Enter or type 'exit' to finish):\n");
    }
    
    int accuracy = calculate_accuracy(original_text, user_input);
    printf("\nYou typed: %s\n", user_input);
    
    if (timed_out) {
        printf("Test ended due to time-out.\n");
    }
    printf("Accuracy: %d%%\n", accuracy);
    printf("Thank you for participating in the typing speed test!\n");
}

int main() {
    start_typing_test();
    return 0;
}