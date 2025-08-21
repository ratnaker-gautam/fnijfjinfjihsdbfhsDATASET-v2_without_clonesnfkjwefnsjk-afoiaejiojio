//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *input_file, *output_file;
    char ch;
    Word words[MAX_WORDS];
    int num_words = 0, i;
    int in_word = false;
    char word[MAX_WORD_LENGTH];
    int word_length = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        exit(1);
    }

    while ((ch = fgetc(input_file))!= EOF) {
        if (isalpha(ch)) {
            in_word = true;
            word[word_length++] = tolower(ch);
        } else {
            in_word = false;
            if (word_length > 0) {
                word[word_length] = '\0';
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    if (num_words >= MAX_WORDS) {
                        printf("Error: Too many unique words.\n");
                        fclose(input_file);
                        fclose(output_file);
                        exit(1);
                    }
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
                word_length = 0;
            }
        }
    }

    if (in_word) {
        word[word_length] = '\0';
        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                fclose(input_file);
                fclose(output_file);
                exit(1);
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fprintf(output_file, "Total number of words: %d\n", num_words);

    for (i = 0; i < num_words; i++) {
        fprintf(output_file, "%s: %d\n", words[i].word, words[i].count);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}