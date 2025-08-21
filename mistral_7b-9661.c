//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
    char name[MAX_NUM_FIELDS][MAX_LINE_LENGTH];
} CsvRecord;

int main(int argc, char *argv[]) {
    FILE *csvFile;
    char line[MAX_LINE_LENGTH];
    char *token;
    int numFields, i, j;

    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    csvFile = fopen(argv[1], "r");

    if (!csvFile) {
        perror("Error opening file");
        return 1;
    }

    CsvRecord record;

    while (fgets(line, sizeof(line), csvFile)) {
        numFields = 0;
        token = strtok(line, ",");

        if (!token) {
            printf("Empty line\n");
            continue;
        }

        strcpy(record.name[numFields++], token);

        while ((token = strtok(NULL, ","))) {
            if (numFields >= MAX_NUM_FIELDS) {
                printf("Too many fields in a record\n");
                break;
            }
            strcpy(record.name[numFields], token);
            numFields++;
        }

        for (i = 0; i < numFields; i++) {
            printf("%s: %s\n", record.name[i], token);
        }
    }

    fclose(csvFile);
    return 0;
}