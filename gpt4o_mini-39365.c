//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT 1024
#define TEXT_COUNT 5

// Function prototypes
void display_welcome_message();
void choice_text(char *text);
double calculate_wpm(double time_taken, int words);
void start_test(const char *text);

int main() {
    srand(time(NULL));  // Seed the random number generator
    char text[MAX_TEXT];

    display_welcome_message();
    choice_text(text);
    start_test(text);

    return 0;
}

void display_welcome_message() {
    printf("--------------------------------------------------\n");
    printf("          Welcome to the Typing Speed Test       \n");
    printf("--------------------------------------------------\n");
    printf("In this test, you will see a phrase on the screen.\n");
    printf("Type it as fast as you can! Let's see how fast you are.\n");
    printf("Ready? Let's begin!\n\n");
}

void choice_text(char *text) {
    // Sample texts to choose from
    const char *texts[TEXT_COUNT] = {
        "The early bird catches the worm.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "To infinity and beyond!"
    };

    // Choose a random text
    int random_index = rand() % TEXT_COUNT;
    strncpy(text, texts[random_index], MAX_TEXT);
    text[MAX_TEXT - 1] = '\0';  // Ensure null termination
}

double calculate_wpm(double time_taken, int words) {
    return (words / time_taken) * 60; // Convert to words per minute
}

void start_test(const char *text) {
    char user_input[MAX_TEXT];
    int word_count = 0;
    double time_taken;
    clock_t start_time, end_time;

    printf("Type the following text:\n");
    printf("\"%s\"\n\n", text);

    // Wait for user to be ready
    printf("Press Enter when you are ready...");
    getchar();

    // Start the timer
    start_time = clock();
    printf("\nStart typing! (Press Enter when done)\n");

    // Read input from user
    fgets(user_input, MAX_TEXT, stdin);
    // Stop the timer
    end_time = clock();
    
    // Calculate the time taken in seconds
    time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Count words in the initial text
    char *token = strtok((char *)text, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }

    // Calculate typing speed
    double wpm = calculate_wpm(time_taken, word_count);

    // Display results
    printf("\n--------------------------------------------------\n");
    printf("Your input: \"%s\"\n", user_input);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Your typing speed: %.2f words per minute (WPM)\n", wpm);
    printf("--------------------------------------------------\n");
}