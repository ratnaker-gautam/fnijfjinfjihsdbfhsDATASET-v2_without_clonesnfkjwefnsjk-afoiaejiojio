//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void process_sentence(char *sentence, WordFrequency *word_frequencies) {
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) <= MAX_WORD_LENGTH) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            int j;
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(word_frequencies[j].word, token) == 0) {
                    word_frequencies[j].frequency++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                strcpy(word_frequencies[j].word, token);
                word_frequencies[j].frequency = 1;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word_frequencies[i].word, "")!= 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        process_sentence(input_buffer, word_frequencies);
        num_words += 1;
    }

    fclose(input_file);

    print_word_frequencies(word_frequencies, num_words);

    return 0;
}