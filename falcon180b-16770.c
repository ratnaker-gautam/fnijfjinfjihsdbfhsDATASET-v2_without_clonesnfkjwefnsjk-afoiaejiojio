//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int wordCount = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long - %s\n", token);
                exit(1);
            }
            for (i = 0; i < wordCount; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                strcpy(words[wordCount].word, token);
                words[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (i = 0; i < wordCount; i++) {
        printf("%s - %d\n", words[i].word, words[i].count);
    }

    return 0;
}