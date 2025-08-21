//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELDS 1000
#define DELIMITER ','

// Structure to hold field values
typedef struct {
    char *name;
    char *value;
} field_t;

// Function to split a line into fields
int split_line(char *line, field_t *fields, int max_fields) {
    int num_fields = 0;
    char *token = strtok(line, DELIMITER);

    while (token!= NULL && num_fields < max_fields) {
        fields[num_fields].name = strdup(token);
        fields[num_fields].value = strdup("");
        num_fields++;
        token = strtok(NULL, DELIMITER);
    }

    return num_fields;
}

// Function to read a CSV file and print its contents
void read_csv_file(FILE *file) {
    char line[MAX_LINE_SIZE];
    field_t fields[MAX_FIELDS];
    int num_fields;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_fields = split_line(line, fields, MAX_FIELDS);

        for (int i = 0; i < num_fields; i++) {
            printf("%s: %s\n", fields[i].name, fields[i].value);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    read_csv_file(file);

    fclose(file);
    return 0;
}