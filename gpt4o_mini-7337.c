//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENTENCES 5
#define MAX_LENGTH 100
#define TIMER_DURATION 30

const char *sentences[MAX_SENTENCES] = {
    "The quick brown fox jumps over the lazy dog.",
    "Pack my box with five dozen liquor jugs.",
    "How razorback-jumping frogs can level six piqued gymnasts!",
    "Sphinx of black quartz, judge my vow.",
    "The five boxing wizards jump quickly."
};

void show_instructions() {
    printf("Welcome to the Cryptic Typing Speed Test!\n");
    printf("You will be given a series of sentences to type.\n");
    printf("Try to match your typing as fast and accurately as you can.\n");
    printf("You will have %d seconds to complete the task.\n", TIMER_DURATION);
    printf("Press Enter to start...\n");
    getchar();
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void typing_test(const char *sentence, int *errors) {
    char input[MAX_LENGTH];
    time_t start, end;

    printf("Type the following sentence:\n");
    printf("\"%s\"\n\n", sentence);

    start = time(NULL);
    
    // Start typing input
    printf("Start typing: ");
    fgets(input, MAX_LENGTH, stdin);
    
    end = time(NULL);

    if (difftime(end, start) > TIMER_DURATION) {
        printf("\nTime's up! You exceeded the %d second limit.\n", TIMER_DURATION);
        return;
    }

    // Compare the typed sentence with the original
    for (int i = 0; i < strlen(sentence); i++) {
        if (input[i] != sentence[i]) {
            (*errors)++;
        }
    }

    // Check for extra characters in input
    if (strlen(input) > strlen(sentence)) {
        *errors += strlen(input) - strlen(sentence);
    }
}

int main() {
    int total_errors = 0;
    int i;
    show_instructions();

    clear_screen();

    for (i = 0; i < MAX_SENTENCES; i++) {
        int errors = 0;
        typing_test(sentences[i], &errors);
        total_errors += errors;

        printf("You made %d error(s) while typing this sentence.\n\n", errors);
        sleep(1); // Pause for a moment before the next round
        clear_screen();
    }

    printf("Test completed! You made a total of %d error(s) across all sentences.\n", total_errors);
    if (total_errors == 0) {
        printf("Perfect typing! Impressive!\n");
    } else {
        printf("Keep practicing to improve your typing speed and accuracy!\n");
    }

    return 0;
}