//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_COUNT 100

typedef struct {
    char field[MAX_FIELD_COUNT][MAX_LINE_LENGTH];
    int field_count;
} CSVRow;

void initialize_csv_row(CSVRow *row) {
    row->field_count = 0;
    for (int i = 0; i < MAX_FIELD_COUNT; i++) {
        memset(row->field[i], 0, MAX_LINE_LENGTH);
    }
}

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int split_csv_line(char *line, CSVRow *row) {
    char *token = strtok(line, ",");
    while (token != NULL && row->field_count < MAX_FIELD_COUNT) {
        strncpy(row->field[row->field_count++], token, MAX_LINE_LENGTH - 1);
        row->field[row->field_count - 1][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null-termination
        token = strtok(NULL, ",");
    }
    return row->field_count;
}

void print_csv_row(CSVRow *row) {
    for (int i = 0; i < row->field_count; i++) {
        printf("Field %d: %s\n", i + 1, row->field[i]);
    }
}

void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Ravage Error: Unable to open file %s\n", filename);
        return;
    }

    char *line = (char *)malloc(MAX_LINE_LENGTH);
    if (!line) {
        fprintf(stderr, "Ravage Error: Memory allocation failure\n");
        fclose(file);
        return;
    }

    int row_count = 0;
    CSVRow row;
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        trim_newline(line); // Trim newline characters

        initialize_csv_row(&row); // Prepare new row structure
        int field_count = split_csv_line(line, &row);

        printf("Row %d:\n", ++row_count);
        print_csv_row(&row);
    }

    free(line);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Ravage Error: No CSV file specified. Enter the wasteland wisely.\n");
        return EXIT_FAILURE;
    }

    fprintf(stdout, "Ravage Initiation: Reading CSV file from the wasteland\n");
    read_csv_file(argv[1]);

    fprintf(stdout, "Ravage Completion: Scavenging the wasteland complete\n");
    return EXIT_SUCCESS;
}