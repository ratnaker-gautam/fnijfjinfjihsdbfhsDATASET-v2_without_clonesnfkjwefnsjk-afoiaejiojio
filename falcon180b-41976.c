//Falcon-180B DATASET v1.0 Category: Text processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    WordCount words[MAX_NUM_LINES];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_lines >= MAX_NUM_LINES) {
                printf("Error: maximum number of lines reached\n");
                exit(1);
            }
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word length exceeds maximum limit\n");
                exit(1);
            }
            strcpy(words[num_lines].word, token);
            words[num_lines].count = 1;
            num_lines++;
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_lines; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}