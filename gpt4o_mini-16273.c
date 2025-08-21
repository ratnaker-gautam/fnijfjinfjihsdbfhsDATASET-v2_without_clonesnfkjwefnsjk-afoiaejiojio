//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define TIME_LIMIT 60

void clear_screen() {
    printf("\033[H\033[J");
}

void display_instructions() {
    clear_screen();
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a text to type.\n");
    printf("You have %d seconds to type it as accurately as possible.\n", TIME_LIMIT);
    printf("Press Enter to start...\n");
    getchar();
}

void get_random_text(char *text) {
    const char *sample_texts[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the end, we will remember not the words of our enemies, but the silence of our friends."
    };

    int random_index = rand() % (sizeof(sample_texts) / sizeof(sample_texts[0]));
    strcpy(text, sample_texts[random_index]);
}

void prompt_user_to_start() {
    printf("Get ready to begin typing...\n");
    printf("Type the following text:\n");
}

void start_typing_test() {
    char text[MAX_TEXT_LENGTH];
    char user_input[MAX_TEXT_LENGTH];
    int mistakes = 0;

    get_random_text(text);
    prompt_user_to_start();
    printf("\n\"%s\"\n", text);
    printf("Press Enter when you're ready...\n");
    getchar();

    time_t start_time = time(NULL);
    printf("Start typing now! Time: 60 seconds.\n");

    while (difftime(time(NULL), start_time) < TIME_LIMIT) {
        // Using fgets to get the user input
        fgets(user_input, MAX_TEXT_LENGTH, stdin);

        // Remove the trailing newline character from fgets
        user_input[strcspn(user_input, "\n")] = 0;

        // Count mistakes by comparing the input
        for (int i = 0; i < strlen(user_input) && i < strlen(text); i++) {
            if (user_input[i] != text[i]) {
                mistakes++;
            }
        }

        if (strcmp(user_input, text) == 0) {
            printf("You've typed the text correctly!\n");
            break;
        } else {
            printf("You made %d mistakes. Keep going!\n", mistakes);
            printf("Type again: ");
        }
    }

    if (mistakes > 0) {
        printf("Time's up! You made a total of %d mistakes.\n", mistakes);
    } else {
        printf("Well done! You typed it perfectly within the time limit.\n");
    }
}

int main() {
    srand(time(NULL));
    
    display_instructions();
    start_typing_test();

    printf("Thanks for participating in the Typing Speed Test!\n");
    return 0;
}