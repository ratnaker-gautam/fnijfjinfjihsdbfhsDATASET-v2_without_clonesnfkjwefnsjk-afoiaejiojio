//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void split_csv_line(char *line, char fields[MAX_FIELDS][MAX_LINE_LENGTH], int *num_fields) {
    char *token;
    *num_fields = 0;

    token = strtok(line, ",");
    while (token != NULL && *num_fields < MAX_FIELDS) {
        strncpy(fields[*num_fields], token, MAX_LINE_LENGTH);
        fields[*num_fields][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null termination
        (*num_fields)++;
        token = strtok(NULL, ",");
    }
}

void print_csv_data(char fields[MAX_FIELDS][MAX_LINE_LENGTH], int num_fields) {
    printf("Parsed CSV Data:\n");
    for (int i = 0; i < num_fields; i++) {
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
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int num_fields;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; // Remove trailing newline
        split_csv_line(line, fields, &num_fields);
        print_csv_data(fields, num_fields);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *csv_file = argv[1];
    read_csv_file(csv_file);
    
    return EXIT_SUCCESS;
}