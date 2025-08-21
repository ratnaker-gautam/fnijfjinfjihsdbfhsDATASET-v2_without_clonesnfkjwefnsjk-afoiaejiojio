//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[]) {
    char *words_list[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear", "quince", "raspberry", "strawberry", "tangerine", "watermelon", "xylophone", "yellow", "zebra"};
    int num_words = sizeof(words_list) / sizeof(char *);

    for (int i = 0; i < MAX_WORDS && i < num_words; i++) {
        strcpy(words[i].word, words_list[i]);
        words[i].length = strlen(words[i].word);
    }
}

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    generate_words(words);

    int num_words = rand() % MAX_WORDS;
    Word *selected_words = malloc(num_words * sizeof(Word));

    for (int i = 0; i < num_words; i++) {
        selected_words[i] = words[rand() % MAX_WORDS];
    }

    int total_chars = 0;
    for (int i = 0; i < num_words; i++) {
        total_chars += selected_words[i].length;
    }

    int num_correct = 0;
    char input[MAX_WORD_LENGTH];

    printf("You will type %d words with a total of %d characters.\n", num_words, total_chars);

    for (int i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, selected_words[i].word);
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, selected_words[i].word) == 0) {
            num_correct++;
        }
    }

    printf("You typed %d out of %d words correctly.\n", num_correct, num_words);

    return 0;
}