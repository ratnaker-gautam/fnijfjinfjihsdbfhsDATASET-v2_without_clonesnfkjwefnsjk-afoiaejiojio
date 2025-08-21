//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_OCCUPATION_LENGTH 100
#define MAX_RECORDS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_OCCUPATION_LENGTH];
} Record;

void parse_line(char *line, Record *record) {
    char *token;

    // Extract Name
    token = strtok(line, ",");
    if (token != NULL) {
        strncpy(record->name, token, MAX_NAME_LENGTH);
    }

    // Extract Age
    token = strtok(NULL, ",");
    if (token != NULL) {
        record->age = atoi(token);
    }

    // Extract Occupation
    token = strtok(NULL, ",");
    if (token != NULL) {
        strncpy(record->occupation, token, MAX_OCCUPATION_LENGTH);
    }
}

void print_record(const Record *record) {
    printf("Name: %s, Age: %d, Occupation: %s\n", record->name, record->age, record->occupation);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Record records[MAX_RECORDS];
    int record_count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Skip the header
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file) != NULL) {
        if (record_count >= MAX_RECORDS) {
            fprintf(stderr, "Maximum record limit reached.\n");
            break;
        }
        parse_line(line, &records[record_count]);
        record_count++;
    }

    fclose(file);

    printf("CSV Records:\n");
    for (int i = 0; i < record_count; i++) {
        print_record(&records[i]);
    }

    return EXIT_SUCCESS;
}