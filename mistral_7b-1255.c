//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_SIZE 100
#define RECORD_SIZE 20

typedef struct {
    char name[11];
    int age;
    float weight;
} Record;

void read_binary_file(FILE *file, Record *records) {
    fread(records, sizeof(Record), FILE_SIZE, file);
}

void write_binary_file(FILE *file, Record *records) {
    fwrite(records, sizeof(Record), FILE_SIZE, file);
}

int main() {
    FILE *file;
    Record *records;
    int i;

    file = fopen("records.bin", "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    records = (Record *) calloc(FILE_SIZE, sizeof(Record));
    if (records == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    for (i = 0; i < FILE_SIZE; i++) {
        strcpy(records[i].name, "John Doe");
        records[i].age = i + 1;
        records[i].weight = (float) (i + 1) * 2.5;
    }

    write_binary_file(file, records);

    fclose(file);
    free(records);

    file = fopen("records.bin", "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    records = (Record *) malloc(FILE_SIZE * sizeof(Record));
    if (records == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    read_binary_file(file, records);

    for (i = 0; i < FILE_SIZE; i++) {
        printf("Name: %s\n", records[i].name);
        printf("Age: %d\n", records[i].age);
        printf("Weight: %.2f\n", records[i].weight);
    }

    fclose(file);
    free(records);

    return 0;
}