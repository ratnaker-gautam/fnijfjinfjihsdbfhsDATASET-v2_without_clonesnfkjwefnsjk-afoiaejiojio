//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

struct word_freq {
    char word[MAX_WORD_LENGTH];
    int freq;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    int line_len = 0;
    int word_count = 0;
    struct word_freq words[MAX_WORDS];

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line_len = strlen(line);
        char *word = line;
        while ((word = strtok(word, " "))!= NULL) {
            if (word_count >= MAX_WORDS) {
                printf("Maximum number of words (%d) exceeded\n", MAX_WORDS);
                fclose(file);
                return 1;
            }
            if (strlen(word) >= MAX_WORD_LENGTH) {
                printf("Word length exceeds maximum limit (%d)\n", MAX_WORD_LENGTH);
                fclose(file);
                return 1;
            }
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            strcpy(words[word_count].word, word);
            words[word_count].freq = 1;
            word_count++;
        }
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].freq);
    }

    return 0;
}