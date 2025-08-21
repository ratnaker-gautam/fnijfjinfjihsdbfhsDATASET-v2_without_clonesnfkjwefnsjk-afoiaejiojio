//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char word[50];
    int count;
} WordCount;

void toLower(char *str) {
    int i = 0;
    while (str[i]) {
        str[i] = tolower(str[i]);
        i++;
    }
}

int isSameWord(const char *word1, const char *word2) {
    int len1 = strlen(word1);
    int len2 = strlen(word2);

    if (len1 != len2) {
        return 0;
    }

    int i = 0;
    for (; i < len1; i++) {
        if (tolower(word1[i]) != tolower(word2[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        printf("Error: Could not open file\n");
        return 1;
    }

    WordCount *wordList = NULL;
    int numWords = 0;

    char line[1024];
    char *token = NULL;
    while (fgets(line, sizeof(line), file)) {
        toLower(line);

        token = strtok(line, " ,.\t\n\r");
        while (token) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (isSameWord(wordList[i].word, token)) {
                    wordList[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                WordCount newWord = {token, 1};
                wordList = realloc(wordList, sizeof(WordCount) * (numWords + 1));
                wordList[numWords++] = newWord;
            }

            token = strtok(NULL, " ,.\t\n\r");
        }
    }

    fclose(file);

    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    free(wordList);

    return 0;
}