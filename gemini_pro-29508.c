//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File header structure
typedef struct {
    char signature[4];
    int version;
    int num_records;
    int record_size;
} file_header;

// Record structure
typedef struct {
    char data[1024];
} record;

// Function to read the file header
file_header read_file_header(FILE *fp) {
    file_header header;
    fread(&header, sizeof(file_header), 1, fp);
    return header;
}

// Function to read a record
record read_record(FILE *fp) {
    record record;
    fread(&record, sizeof(record), 1, fp);
    return record;
}

// Function to write a record
void write_record(FILE *fp, record record) {
    fwrite(&record, sizeof(record), 1, fp);
}

// Function to recover data from a file
void recover_data(FILE *fp) {
    file_header header = read_file_header(fp);

    // Check if the file header is valid
    if (strcmp(header.signature, "DATA") != 0) {
        printf("Error: Invalid file header\n");
        return;
    }

    // Iterate over the records and print the data
    for (int i = 0; i < header.num_records; i++) {
        record record = read_record(fp);
        printf("%s", record.data);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    recover_data(fp);

    fclose(fp);

    return 0;
}