//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 10
#define DELIM ",\\s+"

struct Field {
    char name[50];
    char value[256];
};

void parseLine(char *line, struct Field fields[MAX_FIELDS]) {
    char *token;
    int fieldIndex = 0;

    token = strtok(line, DELIM);
    while (token != NULL && fieldIndex < MAX_FIELDS) {
        strcpy(fields[fieldIndex].name, token);
        token = strtok(NULL, DELIM);
        if (token != NULL) {
            strcpy(fields[fieldIndex].value, token);
        }
        fieldIndex++;
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct Field fields[MAX_FIELDS];

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        parseLine(line, fields);
        for (int i = 0; i < 5; i++) {
            if (strlen(fields[i].name) > 0 && strlen(fields[i].value) > 0) {
                printf("%s: %s\n", fields[i].name, fields[i].value);
            }
        }
    }

    fclose(fp);

    return 0;
}