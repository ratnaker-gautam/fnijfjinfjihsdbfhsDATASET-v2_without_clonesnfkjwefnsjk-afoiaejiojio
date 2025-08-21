//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT_LENGTH 256

void show_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a sentence to type.\n");
    printf("Your goal is to type it as quickly and as accurately as possible.\n");
    printf("Press ENTER when you are ready to start!\n");
    getchar();
}

void get_input_text(char *text) {
    // Provide a sample text for the user to type
    strcpy(text, "The quick brown fox jumps over the lazy dog.");
}

int get_typing_duration(time_t start, time_t end) {
    return (int)difftime(end, start);
}

void calculate_speed(int duration, int words) {
    if (duration > 0) {
        double wpm = (words * 60) / (double)duration;
        printf("Your typing speed: %.2f words per minute\n", wpm);
    } else {
        printf("Could not calculate typing speed due to zero duration.\n");
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];
    char user_input[MAX_TEXT_LENGTH];
    int success_count = 0;
    int total_words = 9; // Number of words in the provided text
    time_t start_time, end_time;

    show_instructions();
    
    get_input_text(input_text);
    printf("Type the following text:\n%s\n", input_text);

    start_time = time(NULL);
    
    // Get user's input
    fgets(user_input, sizeof(user_input), stdin);
    
    end_time = time(NULL);

    // Remove newline character from fgets
    size_t length = strlen(user_input);
    if (length > 0 && user_input[length - 1] == '\n') {
        user_input[length - 1] = '\0';
    }

    // Compare user's input with the input text
    if (strcmp(user_input, input_text) == 0) {
        printf("Well done! Your typing was correct.\n");
        success_count = total_words; // All words were typed correctly
    } else {
        printf("There were some errors in your typing.\n");
        // Count the number of words correctly typed
        char *word = strtok(user_input, " ");
        while (word != NULL) {
            if (strstr(input_text, word) != NULL) {
                success_count++;
            }
            word = strtok(NULL, " ");
        }
    }

    // Get duration in seconds
    int duration = get_typing_duration(start_time, end_time);

    // Calculate typing speed
    calculate_speed(duration, success_count);

    printf("Thank you for participating in the typing speed test!\n");
    return 0;
}