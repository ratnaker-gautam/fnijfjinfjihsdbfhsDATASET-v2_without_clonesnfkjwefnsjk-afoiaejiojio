//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

int main() {
    FILE *file;
    char input_buffer[MAX_WORD_LENGTH];
    char *word;
    word_t words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_WORD_LENGTH, file)!= NULL) {
        input_buffer[strcspn(input_buffer, "\n")] = '\0'; // remove newline character
        word = strtok(input_buffer, " \t\r\n\f\v,.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Reached maximum number of words.\n");
                exit(1);
            }
            strcpy(words[num_words].word, word);
            words[num_words].frequency = 1;
            num_words++;
            word = strtok(NULL, " \t\r\n\f\v,.?!;:");
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s : %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}