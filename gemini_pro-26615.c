//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WORD_COUNT 100
#define MAX_WORD_LENGTH 20
#define DISPLAY_INTERVAL 10

// Data structures
typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int length;
} Word;

// Function prototypes
void generate_words(Word words[], int count);
void display_words(Word words[], int count, int start, int end);
void get_input(char input[], int size);
int compare_words(char input[], Word word);
void calculate_speed(int correct, int incorrect, int time);

// Global variables
Word words[WORD_COUNT];

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate words
    generate_words(words, WORD_COUNT);

    // Display instructions
    printf("Welcome to the Futuristic Typing Speed Test!\n");
    printf("Instructions:\n");
    printf("- Type the words that appear on the screen as quickly and accurately as possible.\n");
    printf("- The test will end after %d words.\n", WORD_COUNT);
    printf("- Press Enter to begin.\n");

    // Wait for user input
    getchar();

    // Start timer
    clock_t start_time = clock();

    // Initialize variables
    int correct = 0;
    int incorrect = 0;
    int current_word = 0;

    // Main loop
    while (current_word < WORD_COUNT) {
        // Display words
        display_words(words, WORD_COUNT, current_word, current_word + DISPLAY_INTERVAL);

        // Get user input
        char input[MAX_WORD_LENGTH + 1];
        get_input(input, MAX_WORD_LENGTH + 1);

        // Compare input to word
        int result = compare_words(input, words[current_word]);

        // Increment counters
        if (result == 0) {
            correct++;
        } else {
            incorrect++;
        }

        // Advance to next word
        current_word++;
    }

    // Stop timer
    clock_t end_time = clock();

    // Calculate time
    int time = (end_time - start_time) / CLOCKS_PER_SEC;

    // Calculate speed
    calculate_speed(correct, incorrect, time);

    return 0;
}

void generate_words(Word words[], int count) {
    for (int i = 0; i < count; i++) {
        // Generate random word length
        int length = rand() % MAX_WORD_LENGTH + 1;

        // Generate random word
        for (int j = 0; j < length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }

        // Terminate word with null character
        words[i].word[length] = '\0';

        // Store word length
        words[i].length = length;
    }
}

void display_words(Word words[], int count, int start, int end) {
    for (int i = start; i < end; i++) {
        if (i < count) {
            printf("%s ", words[i].word);
        } else {
            printf(" ");
        }
    }

    printf("\n");
}

void get_input(char input[], int size) {
    fgets(input, size, stdin);

    // Remove newline character from input
    int length = strlen(input);
    if (input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }
}

int compare_words(char input[], Word word) {
    return strcmp(input, word.word);
}

void calculate_speed(int correct, int incorrect, int time) {
    float speed = (float)(correct + incorrect) / time * 60;
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Time: %d seconds\n", time);
    printf("Speed: %.2f words per minute\n", speed);
}