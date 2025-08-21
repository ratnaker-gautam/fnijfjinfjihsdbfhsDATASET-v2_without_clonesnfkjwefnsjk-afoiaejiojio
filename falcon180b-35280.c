//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORD_COUNT] = { { "", 0 } };
    int num_words = 1;
    int i, j;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token;
        int word_length = 0;

        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[word_length] = tolower(line[i]);
                word_length++;
            } else {
                word[word_length] = '\0';
                if (word_length > 0) {
                    for (j = 0; j < num_words; j++) {
                        if (strcmp(words[j].word, word) == 0) {
                            words[j].count++;
                            break;
                        }
                    }
                    if (j == num_words) {
                        strcpy(words[num_words - 1].word, word);
                        words[num_words - 1].count = 1;
                        num_words++;
                    }
                }
                word_length = 0;
            }
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}