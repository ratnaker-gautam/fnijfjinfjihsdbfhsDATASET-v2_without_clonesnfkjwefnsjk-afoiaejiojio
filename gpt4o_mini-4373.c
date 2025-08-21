//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#define MAX_WORDS 20
#define MAX_WORD_LENGTH 10

const char *cyberpunk_words[MAX_WORDS] = {
    "neon", "hacker", "cyber", "matrix", "synthwave",
    "augmented", "biohacking", "dystopia", "android",
    "datacube", "holo", "glitch", "quantum", "nanotech",
    "cybernetic", "override", "bandwidth", "virtual",
    "megacorp", "shadowrun", "darknet"
};

struct termios orig_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);
    
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void printInstructions() {
    printf("Welcome to the Cyberpunk Typing Speed Test!\n");
    printf("Type the following words as fast as you can:\n");
    printf("------------------------------------------------\n");
}

void generateWords(char generated_words[][MAX_WORD_LENGTH], int word_count) {
    srand(time(NULL));
    for (int i = 0; i < word_count; i++) {
        int index = rand() % MAX_WORDS;
        strncpy(generated_words[i], cyberpunk_words[index], MAX_WORD_LENGTH);
    }
}

void startTypingTest(char generated_words[][MAX_WORD_LENGTH], int word_count) {
    printf("Get ready...\n");
    sleep(2);
    printf("\n");

    for (int i = 0; i < word_count; i++) {
        printf("%s ", generated_words[i]);
    }
    printf("\n\nStart typing: \n");
}

int main() {
    enableRawMode();

    int word_count = 10;
    char generated_words[MAX_WORDS][MAX_WORD_LENGTH];
    generateWords(generated_words, word_count);

    printInstructions();
    startTypingTest(generated_words, word_count);

    clock_t start_time = clock();
    char input[255];
    fgets(input, sizeof(input), stdin);
    clock_t end_time = clock();

    printf("\nYou finished typing!\n");

    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Total time taken: %.2f seconds\n", elapsed_time);

    char *token = strtok(input, " \n");
    int correct_count = 0;

    for (int i = 0; i < word_count && token != NULL; i++) {
        if (strcmp(token, generated_words[i]) == 0) {
            correct_count++;
        }
        token = strtok(NULL, " \n");
    }

    printf("Total words typed: %d\n", word_count);
    printf("Correct words: %d\n", correct_count);
    printf("Accuracy: %.2f%%\n", (correct_count / (float)word_count) * 100);

    // Extra Stats
    double wpm = (correct_count / 5.0) / (elapsed_time / 60);
    printf("Words Per Minute (WPM): %.2f\n", wpm);
    sleep(1);
    
    printf("\nThank you for participating in the Cyberpunk Typing Test!\n");
    
    return 0;
}