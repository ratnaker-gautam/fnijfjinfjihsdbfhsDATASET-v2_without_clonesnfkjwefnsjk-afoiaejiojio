//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} CSVRecord;

typedef struct {
    CSVRecord *records;
    size_t num_records;
    size_t record_size;
} CSVFile;

CSVFile *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    CSVFile *csv = malloc(sizeof(CSVFile));
    if (csv == NULL) {
        fclose(fp);
        return NULL;
    }

    csv->num_records = 0;
    csv->record_size = 0;
    csv->records = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        size_t len = strlen(line);
        if (len == 0) {
            continue;
        }

        if (csv->num_records == 0) {
            csv->record_size = len;
            csv->records = malloc(sizeof(CSVRecord));
            if (csv->records == NULL) {
                fclose(fp);
                free(csv);
                return NULL;
            }
        } else {
            if (len != csv->record_size) {
                fclose(fp);
                free(csv->records);
                free(csv);
                return NULL;
            }
        }

        csv->records[csv->num_records].data = malloc(len + 1);
        if (csv->records[csv->num_records].data == NULL) {
            fclose(fp);
            free(csv->records);
            free(csv);
            return NULL;
        }

        strcpy(csv->records[csv->num_records].data, line);
        csv->records[csv->num_records].len = len;
        csv->num_records++;
    }

    fclose(fp);

    return csv;
}

void csv_close(CSVFile *csv) {
    for (size_t i = 0; i < csv->num_records; i++) {
        free(csv->records[i].data);
    }

    free(csv->records);
    free(csv);
}

CSVRecord *csv_get_record(CSVFile *csv, size_t index) {
    if (index >= csv->num_records) {
        return NULL;
    }

    return &csv->records[index];
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    CSVFile *csv = csv_open(argv[1]);
    if (csv == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    for (size_t i = 0; i < csv->num_records; i++) {
        CSVRecord *record = csv_get_record(csv, i);
        printf("%s", record->data);
    }

    csv_close(csv);

    return 0;
}