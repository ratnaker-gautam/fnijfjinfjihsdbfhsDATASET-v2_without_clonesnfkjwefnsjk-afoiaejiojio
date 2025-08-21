//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FIELDS 20
#define BUFFER_SIZE 1024

struct Field {
    char name[32];
    char value[256];
};

void parse_line(char *line, struct Field fields[MAX_FIELDS]) {
    int i, field_count = 0;
    char *token;

    token = strtok(line, ",");
    while (token != NULL) {
        if (field_count >= MAX_FIELDS) {
            fprintf(stderr, "Error: Too many fields in a line.\n");
            exit(EXIT_FAILURE);
        }

        strcpy(fields[field_count].name, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            strcpy(fields[field_count].value, "");
            break;
        }

        strcpy(fields[field_count].value, token);

        field_count++;

        token = strtok(NULL, ",");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[BUFFER_SIZE];
    char line[BUFFER_SIZE];
    struct Field fields[MAX_FIELDS];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, BUFFER_SIZE, file) != NULL) {
        parse_line(line, fields);

        int i;
        for (i = 0; i < 5 && i < MAX_FIELDS; i++) {
            printf("%s = %s\n", fields[i].name, fields[i].value);
        }
    }

    fclose(file);

    return EXIT_SUCCESS;
}