//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT_LENGTH 256
#define TIME_LIMIT 30

void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a sentence to type within %d seconds.\n", TIME_LIMIT);
    printf("Your score will be calculated based on speed and accuracy.\n");
    printf("Press Enter when you're ready to begin!\n");
    getchar();
}

void generate_random_text(char *text) {
    const char *sample_texts[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be, or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of difficulty lies opportunity.",
        "The only limit to our realization of tomorrow is our doubts of today."
    };
    int index = rand() % (sizeof(sample_texts) / sizeof(sample_texts[0]));
    strncpy(text, sample_texts[index], MAX_TEXT_LENGTH);
}

int calculate_score(const char *original, const char *input) {
    int score = 0;
    int length = strlen(original);
    for (int i = 0; i < length; i++) {
        if (original[i] == input[i]) {
            score++;
        }
    }
    return score;
}

double calculate_speed(int score, time_t elapsed_time) {
    double time_in_minutes = elapsed_time / 60.0;
    if (time_in_minutes == 0) return 0;
    return ((double)score / time_in_minutes);
}

int main() {
    char original_text[MAX_TEXT_LENGTH];
    char user_input[MAX_TEXT_LENGTH];
    time_t start_time, end_time;
    int score;

    srand(time(NULL)); // Seed for random number generation

    display_instructions();
    generate_random_text(original_text);
    
    printf("\nType the following sentence:\n");
    printf("%s\n\n", original_text);

    start_time = time(NULL);
    printf("Start typing... You have %d seconds!\n", TIME_LIMIT);
    printf("Input: ");
    
    // Capture user input with a time limit
    time_t current_time;
    int elapsed_time = 0;
    while (elapsed_time < TIME_LIMIT) {
        fgets(user_input, MAX_TEXT_LENGTH, stdin);
        current_time = time(NULL);
        elapsed_time = current_time - start_time;

        // Break after user input is received
        if (elapsed_time < TIME_LIMIT) {
            break;
        }
    }

    end_time = time(NULL);
    elapsed_time = end_time - start_time;

    // Trimming user input to remove trailing newline character
    size_t input_length = strlen(user_input);
    if (input_length > 0 && user_input[input_length - 1] == '\n') {
        user_input[input_length - 1] = '\0';
    }

    score = calculate_score(original_text, user_input);
    double speed = calculate_speed(score, elapsed_time);

    printf("\nYour results:\n");
    printf("Score (correct letters): %d out of %d\n", score, strlen(original_text));
    printf("Time taken: %ld seconds\n", elapsed_time);
    printf("Typing Speed: %.2f characters per minute\n", speed);

    if (score < strlen(original_text) / 2) {
        printf("Keep practicing, you'll get better!\n");
    } else {
        printf("Great job! You're a good typist!\n");
    }

    return 0;
}