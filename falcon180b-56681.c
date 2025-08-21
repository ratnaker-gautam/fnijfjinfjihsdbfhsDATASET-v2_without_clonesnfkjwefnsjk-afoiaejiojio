//Falcon-180B DATASET v1.0 Category: Text processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    char input_text[1000000];
    char word[MAX_WORD_LENGTH];
    int word_length;
    char delimiter[] = ".,!?;:\"'`-";
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    printf("Enter some text to analyze: ");
    fgets(input_text, sizeof(input_text), stdin);

    for (int i = 0; i < strlen(input_text); i++) {
        if (isalnum(input_text[i])) {
            word_length = 0;
            while (isalnum(input_text[i]) && word_length < MAX_WORD_LENGTH) {
                strncat(word, &input_text[i], 1);
                i++;
                word_length++;
            }
            word[word_length] = '\0';

            bool found = false;
            for (int j = 0; j < num_words; j++) {
                if (strcmp(word, word_frequencies[j].word) == 0) {
                    word_frequencies[j].count++;
                    found = true;
                    break;
                }
            }

            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Too many unique words.\n");
                    exit(1);
                }
                strcpy(word_frequencies[num_words].word, word);
                word_frequencies[num_words].count = 1;
                num_words++;
            }
        }
    }

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }

    return 0;
}