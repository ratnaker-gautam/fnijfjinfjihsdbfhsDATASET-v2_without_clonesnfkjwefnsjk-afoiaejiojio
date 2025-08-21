//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#define KEYWORD_LENGTH 5

typedef struct {
    char keyword[KEYWORD_LENGTH];
    int count;
} keyword_t;

void process_line(char line[], keyword_t keywords[]) {
    int i;
    for (i = 0; i < 10; i++) {
        int j;
        for (j = 0; j < KEYWORD_LENGTH && line[i + j] != '\0'; j++) {
            if (line[i + j] != keywords[i].keyword[j]) {
                break;
            }
            if (j == KEYWORD_LENGTH - 1) {
                keywords[i].count++;
                return;
            }
        }
    }
}

void read_file(FILE *fp, keyword_t keywords[]) {
    char line[1024];
    int i;
    while (fgets(line, sizeof(line), fp) != NULL) {
        process_line(line, keywords);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    keyword_t keywords[10];
    int i;
    for (i = 0; i < 10; i++) {
        strcpy(keywords[i].keyword, "int");
    }

    read_file(fp, keywords);

    for (i = 0; i < 10; i++) {
        printf("The keyword '%s' occurs %d times in the file.\n", keywords[i].keyword, keywords[i].count);
    }

    fclose(fp);
    return 0;
}