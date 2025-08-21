//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define TEXT_COUNT 5
#define MAX_TEXT_LENGTH 256
#define MAX_INPUT_LENGTH 256

const char* texts[TEXT_COUNT] = {
    "The quick brown fox jumps over the lazy dog.",
    "Programming is like magic, but only if you know how to code.",
    "The journey of a thousand miles begins with a single step.",
    "In three words I can sum up everything I've learned about life: It goes on.",
    "To be yourself in a world that is constantly trying to make you something else is the greatest accomplishment."
};

void generate_random_text(char* buffer, int length) {
    int index = rand() % TEXT_COUNT;
    strncpy(buffer, texts[index], length);
    buffer[length - 1] = '\0'; // Ensure null termination
}

void calculate_speed(int time_taken, int characters_typed) {
    float speed = (characters_typed / 5.0) / (time_taken / 60.0); // WPM calculation
    printf("Your typing speed: %.2f words per minute.\n", speed);
}

void calculate_accuracy(const char* original, const char* typed) {
    int correct_chars = 0;
    int length = strlen(original);
    for (int i = 0; i < length; i++) {
        if (original[i] == typed[i]) {
            correct_chars++;
        }
    }
    float accuracy = ((float)correct_chars / length) * 100.0;
    printf("Your accuracy: %.2f%%\n", accuracy);
}

int main() {
    char random_text[MAX_TEXT_LENGTH];
    char user_input[MAX_INPUT_LENGTH];
    int time_taken;

    srand(time(NULL));
    generate_random_text(random_text, MAX_TEXT_LENGTH);
    printf("Type the following text:\n");
    printf("\"%s\"\n\n", random_text);
    
    printf("Press Enter to start...\n");
    getchar();

    clock_t start_time = clock();
    printf("Start typing:\n");

    // Get user input
    fgets(user_input, MAX_INPUT_LENGTH, stdin);
    
    // Remove trailing newline
    user_input[strcspn(user_input, "\n")] = 0;

    clock_t end_time = clock();
    time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC; // seconds

    printf("\nTyping Test Complete!\n");

    calculate_speed(time_taken, strlen(user_input));
    calculate_accuracy(random_text, user_input);

    return 0;
}