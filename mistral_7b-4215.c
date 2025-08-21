//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Keyword {
    char name[20];
    int count;
} Keyword;

void process_line(char *line, Keyword keywords[]) {
    char *token;
    int i;

    token = strtok(line, " ");
    while (token != NULL) {
        for (i = 0; i < 10; i++) {
            if (strcmp(token, keywords[i].name) == 0) {
                keywords[i].count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
}

void read_file(char *filename, Keyword keywords[]) {
    FILE *file;
    char line[1024];

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line, keywords);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    Keyword keywords[10] = {
        {"auto", 0},
        {"break", 0},
        {"case", 0},
        {"char", 0},
        {"const", 0},
        {"continue", 0},
        {"default", 0},
        {"do", 0},
        {"double", 0},
        {"else", 0}
    };

    if (argc != 2) {
        printf("Usage: %s <C file>\n", argv[0]);
        return 1;
    }

    read_file(argv[1], keywords);

    printf("\nFrequency of each C keyword in the file %s:\n\n", argv[1]);
    for (int i = 0; i < 10; i++) {
        printf("%s: %d\n", keywords[i].name, keywords[i].count);
    }

    return 0;
}