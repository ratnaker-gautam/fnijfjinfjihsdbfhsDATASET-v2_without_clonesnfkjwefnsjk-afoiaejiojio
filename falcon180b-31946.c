//Falcon-180B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char word[MAX_STRING_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_STRING_LENGTH];
    WordFrequency words[100];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_STRING_LENGTH, file)!= NULL) {
        int length = strlen(line);
        char *word;
        char *token;
        int i;

        for (i = 0; i < length; i++) {
            if (isspace(line[i])) {
                line[i] = '\0';
                word = strdup(&line[i + 1]);
                token = strtok(line, " ");
                while (token!= NULL) {
                    int j;
                    for (j = 0; j < numWords; j++) {
                        if (strcmp(token, words[j].word) == 0) {
                            words[j].count++;
                            break;
                        }
                    }
                    if (j == numWords) {
                        if (numWords == 100) {
                            printf("Maximum number of words reached.\n");
                            exit(1);
                        }
                        strcpy(words[numWords].word, token);
                        words[numWords].count = 1;
                        numWords++;
                    }
                    token = strtok(NULL, " ");
                }
                free(word);
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}