//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

void generateRandomWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count);
void displayWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count);
void startTypingTest(char words[MAX_WORDS][MAX_WORD_LENGTH], int count, int index, double *totalTime, int *correctTyped);
void getInput(char* input, int length);
void evaluateTest(const char* input, char words[MAX_WORDS][MAX_WORD_LENGTH], int count, int *correctTyped);

int main() {
    srand(time(NULL)); // Seed the random number generator
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 10; // Number of words in the test
    double totalTime = 0;
    int correctTyped = 0;

    generateRandomWords(words, wordCount);
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will type the following words:\n");

    displayWords(words, wordCount);
    printf("\nPress Enter when you are ready to start...\n");
    getchar();

    startTypingTest(words, wordCount, 0, &totalTime, &correctTyped);
    
    printf("\nTest Completed!\n");
    printf("You typed correctly %d out of %d words.\n", correctTyped, wordCount);
    printf("Total time taken: %.2f seconds.\n", totalTime);

    return 0;
}

void generateRandomWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count) {
    const char *sampleWords[] = {
        "apple", "banana", "grape", "orange", "pineapple",
        "strawberry", "watermelon", "blueberry", "kiwi", "mango",
        "peach", "plum", "papaya", "coconut", "lemon",
        "lime", "cherry", "apricot", "fig", "date"
    };

    for (int i = 0; i < count; i++) {
        int randomIndex = rand() % (sizeof(sampleWords) / sizeof(sampleWords[0]));
        strcpy(words[i], sampleWords[randomIndex]);
    }
}

void displayWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

void startTypingTest(char words[MAX_WORDS][MAX_WORD_LENGTH], int count, int index, double *totalTime, int *correctTyped) {
    if (index >= count) {
        return; // Base case: no more words to type
    }

    printf("\nType the next word: %s\n", words[index]);
    char input[MAX_WORD_LENGTH];

    clock_t startTime = clock();
    getInput(input, MAX_WORD_LENGTH);
    clock_t endTime = clock();

    *totalTime += (double)(endTime - startTime) / CLOCKS_PER_SEC;

    evaluateTest(input, words, count, correctTyped);
    
    startTypingTest(words, count, index + 1, totalTime, correctTyped); // Recursive call for next word
}

void getInput(char* input, int length) {
    fgets(input, length, stdin);
    // Remove newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

void evaluateTest(const char* input, char words[MAX_WORDS][MAX_WORD_LENGTH], int count, int *correctTyped) {
    if (*correctTyped < count) {
        for (int i = 0; i < count; i++) {
            if (strcmp(input, words[i]) == 0) {
                (*correctTyped)++;
                break; // Word found
            }
        }
    }
}