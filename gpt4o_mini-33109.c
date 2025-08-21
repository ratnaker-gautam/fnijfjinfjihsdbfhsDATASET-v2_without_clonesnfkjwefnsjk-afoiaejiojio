//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_SIZE 1000

void display_instructions();
void generate_text(char *text, int length);
double calculate_time_taken(struct timespec start, struct timespec end);
void get_user_input(char *input, int length);
int calculate_accuracy(const char *input, const char *original_text);

int main() {
    char original_text[MAX_SIZE];
    char user_input[MAX_SIZE];
    struct timespec start_time, end_time;

    display_instructions();

    // Generate random typing text with a specific length
    generate_text(original_text, 300); // Let's generate 300 characters of text
    printf("\nHere is your text to type:\n");
    printf("%s\n\n", original_text);
    
    // Start the timer
    clock_gettime(CLOCK_MONOTONIC, &start_time);
    
    // User input section
    get_user_input(user_input, sizeof(user_input));

    // Stop the timer
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    // Calculate time taken
    double time_taken = calculate_time_taken(start_time, end_time);

    // Calculate typing accuracy
    int accuracy = calculate_accuracy(user_input, original_text);

    // Display results
    printf("\nResults:\n");
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Accuracy: %d%%\n", accuracy);
    
    return 0;
}

void display_instructions() {
    printf("Welcome to the C Typing Speed Test!\n");
    printf("Your task is to type out the provided text as quickly and accurately as you can.\n");
    printf("Once you start typing, you can hit 'Enter' to submit your input.\n");
    printf("Let's see how fast you can type!\n");
    printf("Press 'Enter' to continue...\n");
    getchar();
}

void generate_text(char *text, int length) {
    const char *sample_text = "The quick brown fox jumps over the lazy dog. "
                              "This is a famous pangram that includes every letter of the alphabet.";
    int sample_length = strlen(sample_text);
    srand(time(0));

    for (int i = 0; i < length; i++) {
        text[i] = sample_text[rand() % sample_length];
    }
    text[length] = '\0'; // Null-terminate the string
}

double calculate_time_taken(struct timespec start, struct timespec end) {
    double elapsed;
    elapsed = (end.tv_sec - start.tv_sec) * 1e9;
    elapsed = (elapsed + (end.tv_nsec - start.tv_nsec)) * 1e-9; // Convert to seconds
    return elapsed;
}

void get_user_input(char *input, int length) {
    printf("Start typing now (you have 60 seconds):\n");
    fgets(input, length, stdin);
}

int calculate_accuracy(const char *input, const char *original_text) {
    int correct_characters = 0;
    int total_characters = strlen(original_text);

    for (int i = 0; i < total_characters; i++) {
        if (input[i] == original_text[i]) {
            correct_characters++;
        }
    }

    return (int)(((double)correct_characters / total_characters) * 100); // Calculate accuracy percentage
}