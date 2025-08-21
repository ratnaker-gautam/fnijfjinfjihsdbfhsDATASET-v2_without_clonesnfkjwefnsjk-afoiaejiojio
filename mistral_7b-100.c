//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void process_line(char *line) {
    int i, j, word_count = 0;
    char *token;

    token = strtok(line, " ,.;:!?\n");
    while (token != NULL) {
        for (i = 0; i < strlen(token); i++) {
            if (isalpha(token[i])) {
                for (j = i; j < strlen(token); j++) {
                    if (!isalpha(token[j])) {
                        token[j] = ' ';
                        token[j + 1] = '\0';
                        break;
                    }
                }
                word_count++;
            }
            token += strlen(token) + 1;
            token = strtok(NULL, " ,.;:!?\n");
        }
        if (word_count > 0) {
            printf("%s: %d\n", token, word_count);
            word_count = 0;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        process_line(line);
    }

    fclose(fp);
    return 0;
}