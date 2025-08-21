//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#define MAX_TEXT_LEN 512
#define TEST_DURATION 60
#define MAX_ERRORS 5

// Function to set terminal in raw mode
void set_raw_mode() {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, &new_termios);
    new_termios.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

// Function to reset terminal to default settings
void reset_terminal(struct termios *orig_termios) {
    tcsetattr(STDIN_FILENO, TCSANOW, orig_termios);
}

// Get a random string of text for the typing test
void get_random_text(char *text, int length) {
    const char *sample_text = "The quick brown fox jumps over the lazy dog.";
    int sample_length = strlen(sample_text);
    int max_length = sample_length > length ? length : sample_length;

    for (int i = 0; i < max_length; i++) {
        text[i] = sample_text[i];
    }
    text[max_length] = '\0';
}

// Measure the typing speed
void measure_typing_speed(char *original_text) {
    char user_input[MAX_TEXT_LEN];
    int errors = 0;
    clock_t start_time = clock();

    printf("Type the following text:\n\n%s\n\n", original_text);
    set_raw_mode();

    while (1) {
        printf("Input: ");
        fgets(user_input, sizeof(user_input), stdin);
        
        // Start timing after the first input
        if (errors == 0) {
            start_time = clock();
        }

        // Keep track of errors
        for (int i = 0; i < strlen(user_input); i++) {
            if (user_input[i] != original_text[i]) {
                errors++;
                if (errors >= MAX_ERRORS) {
                    printf("Too many errors! Please try again later.\n");
                    break;
                }
            }
        }

        if (errors < MAX_ERRORS) {
            printf("You are still typing...\n");
        }

        // Check if the user finished typing
        if (strcmp(user_input, original_text) == 0) {
            break;
        }
    }

    reset_terminal(NULL);
    clock_t end_time = clock();
    double time_spent = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    if (time_spent > 0) {
        double typing_speed = (strlen(original_text) / 5) / (time_spent / 60);
        printf("\nTyping Speed: %.2f WPM with %d errors in %.2f seconds.\n",
               typing_speed, errors, time_spent);
    } else {
        printf("\nTyping Speed: Too fast to measure.\n");
    }
}

// Main function
int main() {
    char text[MAX_TEXT_LEN];

    printf("Welcome to the Typing Speed Test!\n\n");
    get_random_text(text, MAX_TEXT_LEN);
    measure_typing_speed(text);

    return 0;
}