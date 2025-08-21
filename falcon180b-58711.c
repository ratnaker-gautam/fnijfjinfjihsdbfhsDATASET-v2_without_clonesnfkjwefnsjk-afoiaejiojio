//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    WordCount words[MAX_WORDS];

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            int length = strlen(word);
            if (length >= MAX_WORD_LENGTH) {
                printf("Error: word too long.\n");
                fclose(file);
                return 1;
            }
            for (int i = 0; i < length; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    length = i;
                    break;
                }
            }
            word[length] = '\0';
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (word_count >= MAX_WORDS) {
                printf("Error: too many words.\n");
                fclose(file);
                return 1;
            }
            strcpy(words[word_count].word, word);
            words[word_count].count = 1;
            word_count++;
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}