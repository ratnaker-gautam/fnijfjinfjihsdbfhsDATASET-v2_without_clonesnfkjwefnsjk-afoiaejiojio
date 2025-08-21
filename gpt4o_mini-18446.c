//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 1024
#define PROMPT_LENGTH 256

// Function to display the start message
void display_start_message() {
    printf("Welcome to the Peaceful Typing Speed Test!\n");
    printf("Type the following text as quickly and accurately as you can.\n");
    printf("Press Enter when you are ready to begin...\n");
    getchar();
}

// Function to get a random text prompt
void get_random_text(char *prompt) {
    // An array of sample text snippets
    const char *texts[] = {
        "In a gentle way, you can shake the world.",
        "The quieter you become, the more you can hear.",
        "Peace begins with a smile.",
        "An eye for an eye only ends up making the whole world blind.",
        "Do not dwell in the past, do not dream of the future, concentrate the mind on the present moment.",
        "You must be the change you wish to see in the world.",
        "To find peace, you must first be willing to find yourself.",
        "Happiness is when what you think, what you say, and what you do are in harmony."
    };

    // Choosing a random text
    srand(time(NULL));
    int random_index = rand() % (sizeof(texts) / sizeof(texts[0]));
    strncpy(prompt, texts[random_index], PROMPT_LENGTH);
}

// Function to measure typing speed
void measure_typing_speed(const char *prompt) {
    char input[MAX_TEXT_LENGTH];
    clock_t start_time, end_time;
    
    printf("\nYour text:\n\"%s\"\n\n", prompt);
    
    // Start the timer
    printf("Type the text and press Enter:\n");
    start_time = clock();
    fgets(input, sizeof(input), stdin);
    end_time = clock();

    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    // Calculate time taken
    double duration = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Calculate typing speed in words per minute (WPM)
    int word_count = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }

    double wpm = (word_count / duration) * 60;

    // Display results
    printf("\nTime taken: %.2f seconds\n", duration);
    printf("Your typing speed is: %.2f words per minute (WPM)\n", wpm);

    // Check for accuracy
    int correct_chars = 0;
    for (int i = 0; i < strlen(prompt); i++) {
        if (i < strlen(input) && input[i] == prompt[i]) {
            correct_chars++;
        }
    }
    double accuracy = ((double)correct_chars / strlen(prompt)) * 100;

    // Display accuracy
    printf("Your typing accuracy is: %.2f%%\n", accuracy);
}

// Function to display the goodbye message
void display_goodbye_message() {
    printf("\nThank you for participating in the Peaceful Typing Speed Test!\n");
    printf("Remember, typing is a skill that can always be improved.\n");
    printf("Wishing you peace and tranquility in your typing journey.\n");
}

int main() {
    char prompt[PROMPT_LENGTH];

    // Display the start message
    display_start_message();
    
    // Get a random prompt
    get_random_text(prompt);
    
    // Measure typing speed
    measure_typing_speed(prompt);
    
    // Display the goodbye message
    display_goodbye_message();

    return 0;
}