//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of fields in a line
#define MAX_FIELDS 100

// Define the maximum length of a field
#define MAX_FIELD_LEN 100

// Create a struct to store the data from a line
typedef struct {
    char *fields[MAX_FIELDS];
    int num_fields;
} line_data;

// Function to read a line from a file
char *read_line(FILE *f) {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, f);
    return line;
}

// Function to parse a line into fields
line_data parse_line(char *line) {
    line_data data;
    data.num_fields = 0;

    char *field = strtok(line, ",");
    while (field != NULL) {
        data.fields[data.num_fields] = field;
        data.num_fields++;
        field = strtok(NULL, ",");
    }

    return data;
}

// Function to print the data from a line
void print_line(line_data data) {
    for (int i = 0; i < data.num_fields; i++) {
        printf("%s", data.fields[i]);
        if (i < data.num_fields - 1) {
            printf(",");
        }
    }
    printf("\n");
}

// Function to read a CSV file
void read_csv(char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    char *line = NULL;
    while ((line = read_line(f)) != NULL) {
        line_data data = parse_line(line);
        print_line(data);
        free(line);
    }

    fclose(f);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    read_csv(argv[1]);

    return 0;
}