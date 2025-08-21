//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 10

char words[MAX_WORDS][MAX_WORD_LENGTH];
int word_lengths[MAX_WORDS];
int num_words;

void generate_words() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        strcpy(words[i], word);
        word_lengths[i] = length;
    }
    num_words = MAX_WORDS;
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i], word_lengths[i]);
    }
}

int main() {
    generate_words();
    print_words();

    int total_chars = 0;
    int num_correct = 0;
    int num_incorrect = 0;
    int num_skipped = 0;

    printf("Enter your name:\n");
    char name[20];
    scanf("%s", name);

    printf("Welcome, %s! Press enter to begin.\n", name);
    getchar();

    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
        char input[MAX_WORD_LENGTH];
        scanf("%s", input);

        int j;
        for (j = 0; j < strlen(input); j++) {
            if (input[j]!= words[i][j]) {
                break;
            }
        }

        if (j == strlen(input)) {
            num_correct++;
        } else if (j > 0) {
            num_incorrect++;
        } else {
            num_skipped++;
        }

        total_chars += strlen(words[i]);
    }

    printf("\nResults:\n");
    printf("Name: %s\n", name);
    printf("Total characters typed: %d\n", total_chars);
    printf("Correct words: %d\n", num_correct);
    printf("Incorrect words: %d\n", num_incorrect);
    printf("Skipped words: %d\n", num_skipped);

    return 0;
}