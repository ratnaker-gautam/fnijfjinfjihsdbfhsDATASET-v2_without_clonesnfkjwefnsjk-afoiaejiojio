//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 64

void parse_csv_line(char *line, char **fields, int *field_count) {
    char *token;
    *field_count = 0;

    token = strtok(line, ",");
    while (token != NULL) {
        fields[(*field_count)++] = token;
        token = strtok(NULL, ",");
    }
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int field_count;

    if (file == NULL) {
        perror("Unable to open file!");
        exit(EXIT_FAILURE);
    }

    // Read the header line
    if (fgets(line, sizeof(line), file) != NULL) {
        parse_csv_line(line, fields, &field_count);
        
        printf("Headers:\n");
        for (int i = 0; i < field_count; i++) {
            printf("%s\n", fields[i]);
        }
    } else {
        fprintf(stderr, "Error reading the file.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Read each subsequent line
    while (fgets(line, sizeof(line), file) != NULL) {
        parse_csv_line(line, fields, &field_count);

        printf("\nRow Data:\n");
        for (int i = 0; i < field_count; i++) {
            printf("%s\t", fields[i]);
        }
        printf("\n");
    }

    // Close the file
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    read_csv(argv[1]);
    
    return EXIT_SUCCESS;
}