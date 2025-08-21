//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int num_words = 0;

    FILE *dictionary_file = fopen("dictionary.txt", "r");
    if (dictionary_file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dictionary_file)!= NULL) {
        int word_length = strlen(line);
        if (word_length >= MIN_WORD_LENGTH && word_length <= MAX_WORD_LENGTH) {
            strcpy(words[num_words].word, line);
            words[num_words].length = word_length;
            num_words++;
        }
    }

    fclose(dictionary_file);

    int num_trials = 5;
    int max_speed = 0;

    for (int i = 0; i < num_trials; i++) {
        int num_correct = 0;
        int num_words_typed = 0;

        for (int j = 0; j < num_words; j++) {
            printf("%s\n", words[j].word);
            char typed_word[MAX_WORD_LENGTH];
            fgets(typed_word, MAX_WORD_LENGTH, stdin);

            int typed_word_length = strlen(typed_word);
            if (typed_word_length == words[j].length) {
                if (strcmp(typed_word, words[j].word) == 0) {
                    num_correct++;
                }
            }

            num_words_typed++;
        }

        int speed = num_correct * 100 / num_words_typed;
        if (speed > max_speed) {
            max_speed = speed;
        }
    }

    printf("Your average typing speed is %d WPM.\n", max_speed);

    return 0;
}