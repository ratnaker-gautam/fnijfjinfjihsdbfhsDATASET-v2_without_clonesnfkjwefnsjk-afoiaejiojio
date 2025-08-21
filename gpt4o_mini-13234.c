//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROMPT_LENGTH 256
#define MAX_INPUT_LENGTH 256
#define PROMPT_COUNT 5

typedef struct {
    char prompt[MAX_PROMPT_LENGTH];
} PoetryLine;

PoetryLine prompts[PROMPT_COUNT] = {
    {"You are the light that brightens my day, type this phrase without delay."},
    {"In the garden of dreams, our hearts entwine, like words dancing softly on digital line."},
    {"Time ticks slowly, and the stars align, type these sweet words, let your fingers shine."},
    {"Through whispers of love, the sentences flow, type gently and let your affection grow."},
    {"In this labyrinth of symbols, we share a song, type with passion, where we both belong."}
};

void print_instructions() {
    printf("Welcome to the Romantic Typing Speed Test!\n");
    printf("You'll be given phrases to type, one at a time. Each phrase is more romantic than the last,\n");
    printf("As you type, your love will shine through. Let the fingers dance across the keys...\n");
    printf("Press ENTER when you're ready to begin. May love inspire your every keystroke!\n");
    getchar(); // wait for user to press ENTER
}

void get_user_input(char* buffer) {
    fgets(buffer, MAX_INPUT_LENGTH, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int compare_strings(const char* str1, const char* str2) {
    return strcmp(str1, str2) == 0;
}

void display_results(float time_taken, int total_chars, int correct_chars) {
    float speed = (correct_chars / time_taken) * 60; // Words per minute
    printf("\nTime taken: %.2f seconds\n", time_taken);
    printf("Characters typed: %d\n", total_chars);
    printf("Correct characters: %d\n", correct_chars);
    printf("Your typing speed: %.2f characters per minute\n", speed);
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    int total_chars = 0, correct_chars = 0;
    float start_time, end_time;

    print_instructions();

    for (int i = 0; i < PROMPT_COUNT; i++) {
        printf("\n%s\n", prompts[i].prompt);
        total_chars += strlen(prompts[i].prompt); // Count characters in the prompt
        start_time = time(NULL); // Start timing

        printf("Type the above phrase: ");
        get_user_input(user_input);
        end_time = time(NULL); // End timing

        // Compare input with the prompt
        if (compare_strings(user_input, prompts[i].prompt)) {
            printf("Bravo! You've typed it correctly!\n");
            correct_chars += strlen(prompts[i].prompt); // Count correct characters
        } else {
            printf("Oh, the words slipped away like a fleeting dream...\n");
            char* correct = prompts[i].prompt;
            printf("Correct: \"%s\"\n", correct);
            printf("Your input:   \"%s\"\n", user_input);
        }

        float time_taken = difftime(end_time, start_time);
        printf("You took %.2f seconds to type this phrase.\n", time_taken);
    }

    display_results(end_time - start_time, total_chars, correct_chars);

    printf("\nThank you for participating in this poetic dance of words!\n");
    printf("May your typing continue with the same passion that fills your heart.\n");
    
    return 0;
}