//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 32
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordInfo;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char *word;
    WordInfo words[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " \t\r\n\f\v,.!?;:\"'");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                fprintf(stderr, "Word \"%s\" is too long\n", word);
                return 1;
            }

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    fprintf(stderr, "Word \"%s\" contains non-alphabetic characters\n", word);
                    return 1;
                }
            }

            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Maximum number of words (%d) reached\n", MAX_WORDS);
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;

            word = strtok(NULL, " \t\r\n\f\v,.!?;:\"'");
        }
    }

    fclose(file);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}