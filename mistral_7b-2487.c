//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} TWord;

void toLowerCase(char *str) {
    int i;
    for (i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int myStrcmp(char *str1, char *str2) {
    int i;
    for (i = 0; str1[i] && str1[i] == str2[i]; i++);
    return str1[i] < str2[i] ? -1 : str1[i] > str2[i] ? 1 : 0;
}

int main() {
    FILE *fp;
    int i, j, wordIndex, totalWords;
    TWord words[MAX_WORDS];
    char line[1024], word[WORD_LENGTH];

    fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    totalWords = 0;
    while (fgets(line, sizeof(line), fp)) {
        toLowerCase(line);
        i = 0;
        wordIndex = -1;
        while (line[i] && wordIndex == -1) {
            i++;
            if (isspace(line[i])) {
                if (i > 0 && i < sizeof(line) - 1) {
                    line[i] = '\0';
                    strcpy(word, &line[i - 1]);
                    for (j = 0; j < totalWords; j++) {
                        if (0 == myStrcmp(words[j].word, word)) {
                            words[j].count++;
                            wordIndex = j;
                            break;
                        }
                    }
                    if (wordIndex == -1) {
                        if (totalWords < MAX_WORDS) {
                            strcpy(words[totalWords].word, word);
                            words[totalWords].count = 1;
                            totalWords++;
                        } else {
                            printf("Warning: Maximum number of words reached.\n");
                            break;
                        }
                    }
                }
            }
        }
    }

    fclose(fp);

    printf("Top %d words and their frequencies:\n", 10);
    for (i = 0; i < 10 && i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}