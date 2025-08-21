//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256
#define MAX_ROWS 100

typedef struct {
    char fields[MAX_ROWS][MAX_FIELD_LENGTH];
    int field_count;
} CSVRow;

typedef struct {
    CSVRow *rows;
    int row_count;
} CSVData;

CSVData *create_csv_data(int max_rows) {
    CSVData *data = (CSVData *)malloc(sizeof(CSVData));
    data->rows = (CSVRow *)malloc(max_rows * sizeof(CSVRow));
    data->row_count = 0;
    return data;
}

void free_csv_data(CSVData *data) {
    free(data->rows);
    free(data);
}

int split_line(char *line, CSVRow *row) {
    char *token = strtok(line, ",");
    row->field_count = 0;

    while (token != NULL) {
        strncpy(row->fields[row->field_count], token, MAX_FIELD_LENGTH);
        row->fields[row->field_count][MAX_FIELD_LENGTH - 1] = '\0'; // Null-terminate
        row->field_count++;
        token = strtok(NULL, ",");
    }
    return row->field_count;
}

void read_csv(const char *filename, CSVData *data) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "A raven flies past as the file refuses to open: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && data->row_count < MAX_ROWS) {
        CSVRow row;
        if (split_line(line, &row) > 0) {
            data->rows[data->row_count++] = row;
        }
    }

    fclose(file);
}

void print_csv(const CSVData *data) {
    for (int i = 0; i < data->row_count; i++) {
        printf("Row %d: ", i + 1);
        for (int j = 0; j < data->rows[i].field_count; j++) {
            printf("\"%s\"", data->rows[i].fields[j]);
            if (j < data->rows[i].field_count - 1) {
                printf(" | ");
            }
        }
        printf("\n");
    }
}

void intertwine_minds() {
    printf("The existential dread of untraveled paths looms.\n");
}

void evoke_memories() {
    printf("Echoes of forgotten dreams cascade into the void...\n");
}

void dance_with_csv(const char *filename) {
    CSVData *data = create_csv_data(MAX_ROWS);
    read_csv(filename, data);
    
    printf("As the lines between reality blur and twist, behold the CSV that lies...\n");
    print_csv(data);

    free_csv_data(data);
    intertwine_minds();
    evoke_memories();
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "In the twilight of the command line, the usage holds the key:\n");
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    const char *filename = argv[1];
    dance_with_csv(filename);

    printf("Our journey through the CSV sands drawn has come to an ephemeral end...\n");
    
    return 0;
}