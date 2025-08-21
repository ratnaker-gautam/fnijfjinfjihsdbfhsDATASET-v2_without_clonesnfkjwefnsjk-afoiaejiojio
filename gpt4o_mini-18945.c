//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10
#define FIELD_LENGTH 50

typedef struct {
    char field[MAX_FIELDS][FIELD_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int total_records;
} Dataset;

Dataset dataset;

void init_dataset() {
    dataset.total_records = 0;
}

int load_data(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) && dataset.total_records < MAX_RECORDS) {
        char *token = strtok(line, ",");
        int field_count = 0;
        
        while (token != NULL && field_count < MAX_FIELDS) {
            strncpy(dataset.records[dataset.total_records].field[field_count], token, FIELD_LENGTH);
            token = strtok(NULL, ",");
            field_count++;
        }
        dataset.total_records++;
    }

    fclose(file);
    return 0;
}

void print_data() {
    for (int i = 0; i < dataset.total_records; i++) {
        for (int j = 0; j < MAX_FIELDS; j++) {
            if (strlen(dataset.records[i].field[j]) > 0) {
                printf("%s", dataset.records[i].field[j]);
                if (j < MAX_FIELDS - 1) {
                    printf(", ");
                }
            }
        }
        printf("\n");
    }
}

void search_by_field(const char *field, const char *value) {
    printf("Searching for '%s' in field...\n", value);
    for (int i = 0; i < dataset.total_records; i++) {
        for (int j = 0; j < MAX_FIELDS; j++) {
            if (strncmp(dataset.records[i].field[j], field, FIELD_LENGTH) == 0 && 
                strncmp(dataset.records[i].field[j], value, FIELD_LENGTH) == 0) {
                printf("Record found: ");
                print_data(); // Print the full record
                return; // Once the record is found, exit the function
            }
        }
    }
    printf("Record not found\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    init_dataset();
    if (load_data(argv[1]) != 0) {
        return EXIT_FAILURE;
    }

    printf("Data loaded successfully.\n");
    print_data();

    // Example search by field
    char search_field[FIELD_LENGTH];
    char search_value[FIELD_LENGTH];
    printf("Enter field name to search: ");
    scanf("%s", search_field);
    printf("Enter value to search: ");
    scanf("%s", search_value);

    search_by_field(search_field, search_value);

    return EXIT_SUCCESS;
}