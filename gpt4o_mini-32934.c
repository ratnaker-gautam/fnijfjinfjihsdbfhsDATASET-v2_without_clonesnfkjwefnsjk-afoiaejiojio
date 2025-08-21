//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void parse_line(char *line, char **fields) {
    char *token;
    int field_count = 0;

    token = strtok(line, ",");
    while (token != NULL) {
        fields[field_count++] = token;
        token = strtok(NULL, ",");
    }
    fields[field_count] = NULL; // Mark the end of fields
}

void print_fields(char **fields) {
    for (int i = 0; fields[i] != NULL; i++) {
        printf("Field %d: %s\n", i, fields[i]);
    }
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        parse_line(line, fields);
        print_fields(fields);
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_csv(argv[1]);

    return 0;
}