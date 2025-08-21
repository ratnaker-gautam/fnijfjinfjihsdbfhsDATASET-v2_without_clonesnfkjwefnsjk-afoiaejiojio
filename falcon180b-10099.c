//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int score;
} WordScore;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    char *token;
    WordScore words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in sentence.\n");
                return 1;
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].score++;
                    break;
                }
            }

            if (i == num_words) {
                words[num_words].word = strdup(token);
                words[num_words].score = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Sentiment analysis results:\n");
    for (i = 0; i < num_words; i++) {
        if (words[i].score > 0) {
            printf("%s: %d\n", words[i].word, words[i].score);
        }
    }

    return 0;
}