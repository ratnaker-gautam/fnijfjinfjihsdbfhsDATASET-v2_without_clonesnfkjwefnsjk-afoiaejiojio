//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    WordCount words[NUM_WORDS];
    int i, j, k;
    char *token;

    // Initialize all word counts to zero
    for (i = 0; i < NUM_WORDS; i++) {
        words[i].count = 0;
    }

    // Open the log file
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    // Read the log file and count the occurrence of each word
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            k = 0;
            while (k < strlen(token)) {
                if (isalpha(token[k])) {
                    j = 0;
                    while (j < NUM_WORDS && words[j].count > 0) {
                        if (strcmp(words[j].word, token) == 0) {
                            words[j].count++;
                            break;
                        }
                        j++;
                    }
                    if (j == NUM_WORDS) {
                        strcpy(words[j].word, token);
                        words[j].count++;
                    }
                }
                k++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < NUM_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    // Close the log file
    fclose(fp);

    return 0;
}