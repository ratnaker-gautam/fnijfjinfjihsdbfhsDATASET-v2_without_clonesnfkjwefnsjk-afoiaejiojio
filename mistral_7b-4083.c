//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 256

void process_line(char fields[MAX_FIELDS][MAX_FIELD_LENGTH], char *line) {
    char *token;
    int i = 0;

    // Tokenize the line by comma
    token = strtok(line, ",");

    // Store each field in an array
    while (token != NULL && i < MAX_FIELDS) {
        strcpy(fields[i], token);
        token = strtok(NULL, ",");
        i++;
    }
}

int main(int argc, char **argv) {
    FILE *file;
    char line[1024];
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];

    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    printf("Parsing CSV file:\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(fields, line);
        int i;

        for (i = 0; i < MAX_FIELDS; i++) {
            if (fields[i][0] != '\0') {
                printf("Field %d: %s\n", i, fields[i]);
            }
        }

        memset(fields, 0, sizeof(fields));
    }

    fclose(file);
    return 0;
}