//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void strip_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

void parse_csv_line(char *line, char fields[MAX_FIELDS][MAX_LINE_LENGTH], int *num_fields) {
    char *token;
    *num_fields = 0;

    token = strtok(line, ",");
    while (token != NULL && *num_fields < MAX_FIELDS) {
        strcpy(fields[*num_fields], token);
        (*num_fields)++;
        token = strtok(NULL, ",");
    }
}

void print_csv_fields(char fields[MAX_FIELDS][MAX_LINE_LENGTH], int num_fields) {
    for (int i = 0; i < num_fields; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

int read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int num_fields;

    while (fgets(line, sizeof(line), file)) {
        strip_newline(line); // Removing the trailing newline character
        parse_csv_line(line, fields, &num_fields);
        print_csv_fields(fields, num_fields);
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    if (read_csv(filename) != 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}