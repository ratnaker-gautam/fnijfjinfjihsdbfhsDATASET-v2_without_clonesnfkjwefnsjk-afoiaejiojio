//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_words(struct word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        int length = rand() % (MAX_WORD_LENGTH - 2) + 2;
        words[i].length = length;
        int j;
        for (j = 0; j < length; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].word[length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    struct word words[MAX_WORDS];
    generate_words(words);

    int correct_words = 0;
    int incorrect_words = 0;
    int total_words = 0;

    int current_word_index = 0;
    while (current_word_index < MAX_WORDS) {
        printf("Type the word '%s':\n", words[current_word_index].word);
        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[current_word_index].word) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        total_words++;
        current_word_index++;
        if (current_word_index >= MAX_WORDS) {
            current_word_index = 0;
        }
    }

    printf("You typed %d words correctly and %d words incorrectly.\n", correct_words, incorrect_words);
    printf("Your accuracy is %.2f%%\n", (float)correct_words / total_words * 100);

    return 0;
}