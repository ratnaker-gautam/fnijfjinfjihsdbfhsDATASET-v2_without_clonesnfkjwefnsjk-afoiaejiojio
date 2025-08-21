//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char buffer[MAX_SIZE];
    int count = 0;
    WordCount words[MAX_SIZE];

    while (fgets(buffer, MAX_SIZE, fp)!= NULL) {
        count++;
        char *token = strtok(buffer, " \t\n\r\f\v");
        while (token!= NULL) {
            int i;
            for (i = 0; i < count; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == count) {
                if (count == MAX_SIZE) {
                    printf("Error: Too many words\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(words[count].word, token);
                words[count].count = 1;
                count++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Total words: %d\n", count);

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}