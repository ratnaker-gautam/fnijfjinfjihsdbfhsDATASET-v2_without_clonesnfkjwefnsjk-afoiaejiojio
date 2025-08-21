//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Function to clear the screen
void clear_screen() {
    // ANSI escape code for clearing the terminal screen
    printf("\033[H\033[J");
}

// Function to display instructions
void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a passage to type. Press Enter to start!\n");
    printf("Try to type the passage as quickly and accurately as you can.\n\n");
}

// Function to return the test string
const char *get_test_string() {
    return "The quick brown fox jumps over the lazy dog. "
           "Pack my box with five dozen liquor jugs.";
}

// Function to get the current time in milliseconds
long long current_time_millis() {
    struct timeval time;
    gettimeofday(&time, NULL);
    return (time.tv_sec * 1000LL) + (time.tv_usec / 1000);
}

// Function to calculate typing speed
void calculate_speed(long long start_time, long long end_time, int character_count) {
    long long duration = end_time - start_time; // duration in milliseconds
    double seconds = duration / 1000.0;
    
    if (seconds > 0) {
        double speed = (character_count / seconds) * 60; // characters per minute
        printf("Typing Speed: %.2f characters per minute\n", speed);
    } else {
        printf("Error in calculating speed!\n");
    }
}

// Function to compare user input with the test string
int calculate_accuracy(const char *input, const char *test_string) {
    int correct = 0;
    for (size_t i = 0; i < strlen(test_string); ++i) {
        if (input[i] == test_string[i]) {
            correct++;
        }
    }
    return correct;
}

// Main function
int main() {
    char user_input[256];
    const char *test_string = get_test_string();
    
    clear_screen();
    display_instructions();
    
    getchar(); // Wait for the user to press Enter
    
    clear_screen();
    printf("Type the following:\n\n");
    printf("%s\n\n", test_string);
    printf("Start typing now...\n");

    long long start_time = current_time_millis();
    
    // Read user input
    fgets(user_input, sizeof(user_input), stdin);
    
    long long end_time = current_time_millis();
    
    // Calculate the number of characters in the test string
    int character_count = strlen(test_string);
    
    // Calculate typing speed
    calculate_speed(start_time, end_time, character_count);
    
    // Calculate accuracy
    int correct_characters = calculate_accuracy(user_input, test_string);
    double accuracy = ((double)correct_characters / character_count) * 100;
    
    printf("Accuracy: %.2f%%\n", accuracy);
    
    return 0;
}