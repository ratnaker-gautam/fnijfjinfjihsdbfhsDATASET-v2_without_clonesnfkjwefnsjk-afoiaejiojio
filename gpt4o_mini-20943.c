//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

void parse_csv_line(char *line) {
    char *fields[MAX_FIELDS];
    int field_count = 0;

    // Split the line using commas
    char *token = strtok(line, ",");
    while (token != NULL && field_count < MAX_FIELDS) {
        fields[field_count++] = token;
        token = strtok(NULL, ",");
    }

    // Print the fields
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        parse_csv_line(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv_file(argv[1]);
    return EXIT_SUCCESS;
}