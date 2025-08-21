//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 10000
#define WORD_SIZE 50
typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;
void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        }
        i++;
    }
}
int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int numWords = 0;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Could not open file\n");
        return 1;
    }
    char line[1024];
    char *token;
    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        token = strtok(line, " ,.-:;!?(){}[]|\\\"\n\t");
        while (token != NULL) {
            int i = 0;
            while (words[i].count > 0 && strcmp(words[i].word, token) != 0) {
                i++;
            }
            if (words[i].count > 0) {
                words[i].count++;
            } else {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ,.-:;!?(){}[]|\\\"\n\t");
        }
    }
    fclose(file);
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }
    return 0;
}