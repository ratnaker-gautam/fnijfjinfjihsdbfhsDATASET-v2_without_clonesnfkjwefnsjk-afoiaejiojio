//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// A Shakespearean appeal for CSV reading
void chant_open(FILE **file, const char *filename) {
    *file = fopen(filename, "r");
    if (*file == NULL) {
        fprintf(stderr, "Alas, the file cannot be opened: %s\n", filename);
        exit(EXIT_FAILURE);
    }
}

// A graceful closure to the file of woe
void sonnet_close(FILE *file) {
    fclose(file);
    printf("Thus ends the tale of our data's journey.\n");
}

// The noble reading of a singular line from the CSV
void read_line(char *buffer, FILE *file) {
    if (fgets(buffer, MAX_LINE_LENGTH, file) == NULL) {
        perror("Oh no, failure to read the line of destiny");
    }
}

// Splitting the line into fields, as lovers may be cast apart
void split_fields(const char *line, char fields[MAX_FIELDS][MAX_LINE_LENGTH], int *num_fields) {
    char *token;
    char line_copy[MAX_LINE_LENGTH];
    strcpy(line_copy, line);
    *num_fields = 0;

    token = strtok(line_copy, ",");
    while (token != NULL && *num_fields < MAX_FIELDS) {
        strcpy(fields[*num_fields], token);
        (*num_fields)++;
        token = strtok(NULL, ",");
    }
}

// A dialogue between the CSV and the reader
void read_csv(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int num_fields;

    chant_open(&file, filename);
    printf("O wondrous CSV, we implore to read thy essence!\n");

    while (!feof(file)) {
        read_line(line, file);
        split_fields(line, fields, &num_fields);

        // Presenting the unrolled fields
        printf("In this line, we find:\n");
        for (int i = 0; i < num_fields; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("\n");
    }

    sonnet_close(file);
}

// The main act, where our story unfolds
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Oh, fairest reader, provide thy CSV filename thus: ./csv_reader <filename>\n");
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    read_csv(filename);
    
    return EXIT_SUCCESS;
}