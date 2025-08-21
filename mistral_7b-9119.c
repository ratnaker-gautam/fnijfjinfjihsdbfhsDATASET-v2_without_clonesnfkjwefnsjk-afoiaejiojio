//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_FIELDS 50
#define MAX_FIELD_LENGTH 100

typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
} CsvLine;

void parse_line(char *line, CsvLine *csv_line) {
    char *token;
    int field_index = 0;

    token = strtok(line, ",");

    while (token != NULL) {
        strcpy(csv_line->fields[field_index], token);
        field_index++;

        if (field_index >= MAX_FIELDS) {
            fprintf(stderr, "Error: Too many fields in a line.\n");
            exit(EXIT_FAILURE);
        }

        token = strtok(NULL, ",");
    }
}

int main() {
    FILE *file;
    CsvLine csv_lines[MAX_LINES];
    char line[MAX_FIELD_LENGTH];
    int line_index = 0;

    if ((file = fopen("survival_data.csv", "r")) == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, MAX_FIELD_LENGTH, file) != NULL) {
        parse_line(line, &csv_lines[line_index]);
        line_index++;

        if (line_index >= MAX_LINES) {
            fprintf(stderr, "Error: Too many lines in the file.\n");
            exit(EXIT_FAILURE);
        }
    }

    fclose(file);

    printf("Survival data:\n");

    for (int i = 0; i < line_index; i++) {
        for (int j = 0; j < strlen(csv_lines[i].fields[0]); j++) {
            printf("%c", toupper(csv_lines[i].fields[0][j]));
        }
        printf(": ");

        for (int k = 0; k < strlen(csv_lines[i].fields[1]); k++) {
            printf("%c", isdigit(csv_lines[i].fields[1][k]) ? csv_lines[i].fields[1][k] : '*');
        }

        printf("\n");
    }

    return EXIT_SUCCESS;
}