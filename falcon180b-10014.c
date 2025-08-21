//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    file = fopen("textfile.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);

    printf("Enter a search term: ");
    scanf("%s", line);

    int found = 0;
    for (int i = 0; i < numWords; i++) {
        if (strcmp(line, words[i].word) == 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No results found.\n");
    }

    return 0;
}