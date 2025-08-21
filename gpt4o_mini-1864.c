//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 50

typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int record_count;
} Dataset;

void loadData(const char *filename, Dataset *dataset) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[256];
    dataset->record_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (dataset->record_count >= MAX_RECORDS) {
            break;
        }
        char *token = strtok(line, ",");
        int field_count = 0;

        while (token && field_count < MAX_FIELDS) {
            strncpy(dataset->records[dataset->record_count].fields[field_count], token, MAX_FIELD_LENGTH);
            token = strtok(NULL, ",");
            field_count++;
        }
        dataset->record_count++;
    }

    fclose(file);
}

void printDataset(const Dataset *dataset) {
    for (int i = 0; i < dataset->record_count; i++) {
        for (int j = 0; j < MAX_FIELDS; j++) {
            printf("%s", dataset->records[i].fields[j]);
            if (j < MAX_FIELDS - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

void findUniqueValues(const Dataset *dataset, int field_index) {
    char unique_values[MAX_RECORDS][MAX_FIELD_LENGTH];
    int count = 0;

    for (int i = 0; i < dataset->record_count; i++) {
        int unique = 1;
        for (int j = 0; j < count; j++) {
            if (strcmp(dataset->records[i].fields[field_index], unique_values[j]) == 0) {
                unique = 0;
                break;
            }
        }
        if (unique) {
            strncpy(unique_values[count], dataset->records[i].fields[field_index], MAX_FIELD_LENGTH);
            count++;
        }
    }

    printf("Unique values in field %d:\n", field_index);
    for (int i = 0; i < count; i++) {
        printf("%s\n", unique_values[i]);
    }
}

void summarizeField(const Dataset *dataset, int field_index) {
    int sum = 0;
    int count = 0;

    for (int i = 0; i < dataset->record_count; i++) {
        int value = atoi(dataset->records[i].fields[field_index]);
        sum += value;
        count++;
    }

    double average = (double)sum / count;
    printf("Summary of field %d:\n", field_index);
    printf("Count: %d, Sum: %d, Average: %.2f\n", count, sum, average);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <datafile.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Dataset dataset;
    loadData(argv[1], &dataset);
    printDataset(&dataset);

    for (int i = 0; i < MAX_FIELDS; i++) {
        if (strlen(dataset.records[0].fields[i]) > 0) {
            printf("\nProcessing field %d:\n", i);
            findUniqueValues(&dataset, i);
            summarizeField(&dataset, i);
        }
    }

    return EXIT_SUCCESS;
}