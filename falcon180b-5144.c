//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_TIME 60

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word *words) {
    srand(time(NULL));
    char letters[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % 5 + 5;
        char word[MAX_WORD_LENGTH] = {0};
        for (int j = 0; j < length; j++) {
            word[j] = letters[rand() % strlen(letters)];
        }
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

int main() {
    Word words[MAX_WORDS];
    generate_words(words);

    int correct_words = 0;
    int incorrect_words = 0;
    int total_words = 0;
    int total_chars = 0;
    int total_time = 0;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type as many words as possible.\n", MAX_TIME);
    printf("Press enter to begin...\n");
    fflush(stdout);
    fgets(NULL, 0, stdin);

    clock_t start_time = clock();

    while (total_time < MAX_TIME) {
        Word word = words[total_words % MAX_WORDS];
        total_words++;
        total_chars += word.length;

        char input[MAX_WORD_LENGTH] = {0};
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(word.word, input) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        total_time = (clock() - start_time) / (double) CLOCKS_PER_SEC;
    }

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correct_words, incorrect_words);
    printf("Your typing speed is %d characters per second.\n", total_chars / total_time);

    return 0;
}