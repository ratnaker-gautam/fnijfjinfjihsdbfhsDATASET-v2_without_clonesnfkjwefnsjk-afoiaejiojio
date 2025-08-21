//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define MAX_INPUT_LENGTH 256

void clear_screen() {
    printf("\033[H\033[J");
}

void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n\n");
    printf("Type the given text as accurately and quickly as you can.\n");
    printf("You will be shown your time taken and accuracy after you've finished.\n");
    printf("Press Enter to begin...\n");
    getchar();
    clear_screen();
}

void generate_text(char* text) {
    strcpy(text, "The quick brown fox jumps over the lazy dog.");
}

int calculate_accuracy(const char* original, const char* input) {
    int correct_chars = 0;
    int i;
    for (i = 0; i < strlen(original) && i < strlen(input); i++) {
        if (original[i] == input[i]) {
            correct_chars++;
        }
    }
    return (correct_chars * 100) / strlen(original);
}

void start_typing_test() {
    char original_text[MAX_TEXT_LENGTH];
    char user_input[MAX_INPUT_LENGTH];
    int accuracy;
    clock_t start_time, end_time;
    double time_spent;

    generate_text(original_text);
    
    printf("Type the following text:\n");
    printf("%s\n\n", original_text);
    
    start_time = clock();
    fgets(user_input, MAX_INPUT_LENGTH, stdin);
    // Remove newline character
    user_input[strcspn(user_input, "\n")] = 0;
    end_time = clock();

    time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    accuracy = calculate_accuracy(original_text, user_input);

    clear_screen();
    printf("Results:\n");
    printf("Time taken: %.2f seconds\n", time_spent);
    printf("Accuracy: %d%%\n", accuracy);
}

int main() {
    char choice;

    while (1) {
        display_instructions();

        start_typing_test();

        printf("Do you want to take the test again? (y/n): ");
        choice = getchar();
        getchar();  // consume the newline character
        clear_screen();

        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
    }

    return 0;
}