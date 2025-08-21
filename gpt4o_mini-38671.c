//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define MAX_INPUT_LENGTH 256
#define TIME_LIMIT 30 // in seconds

// Function to display instructions
void display_instructions() {
    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be given a line of text to type.\n");
    printf("Try to type it as fast and as accurately as you can!\n");
    printf("You will have a maximum of %d seconds to complete the test.\n", TIME_LIMIT);
    printf("Press Enter when you're ready to start...\n");
    getchar(); // Wait for the user to press Enter
}

// Function to get a random line of text
const char* get_random_text() {
    const char* texts[] = {
        "The quick brown fox jumps over the lazy dog.",
        "C programming is fun and interesting.",
        "A journey of a thousand miles begins with a single step.",
        "All our dreams can come true if we have the courage to pursue them.",
        "Success usually comes to those who are too busy to be looking for it.",
        "Don't watch the clock; do what it does. Keep going.",
        "You miss 100% of the shots you don’t take."
    };
    return texts[rand() % (sizeof(texts) / sizeof(texts[0]))];
}

// Function to calculate accuracy
float calculate_accuracy(const char* original, const char* input) {
    int correct_chars = 0;
    int total_chars = strlen(original);
    for (int i = 0; i < total_chars; i++) {
        if (original[i] == input[i]) {
            correct_chars++;
        }
    }
    return ((float)correct_chars / total_chars) * 100;
}

// Function to get typing input
void get_typing_input(const char* text, char* input) {
    printf("\nType the following text:\n");
    printf("\"%s\"\n\n", text);
    printf("Start typing: ");
    time_t start_time = time(NULL);
    // Allow user to type for TIME_LIMIT seconds
    fgets(input, MAX_INPUT_LENGTH, stdin);
    time_t end_time = time(NULL);
    if (difftime(end_time, start_time) > TIME_LIMIT) {
        printf("Time's up!\n");
    }
}

// Main testing function
void run_typing_test() {
    char input[MAX_INPUT_LENGTH];
    const char* text = get_random_text();
    
    get_typing_input(text, input);
    
    // Normalize user input for comparison
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    float accuracy = calculate_accuracy(text, input);
    int text_length = strlen(text);
    int input_length = strlen(input);

    printf("\nResults:\n");
    printf("Original Text: \"%s\"\n", text);
    printf("Your Input: \"%s\"\n", input);
    printf("Accuracy: %.2f%%\n", accuracy);
    printf("Original Text Length: %d characters\n", text_length);
    printf("Your Input Length: %d characters\n", input_length);

    if (accuracy < 100.0) {
        printf("Try again to improve your score!\n");
    } else {
        printf("Perfect typing! Well done!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed randomness
    display_instructions();
    run_typing_test();
    return 0;
}