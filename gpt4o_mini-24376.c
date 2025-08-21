//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void parseLine(char *line, char **columns, int *columnCount) {
    char *token;
    *columnCount = 0;
    token = strtok(line, ",");
    while (token != NULL && *columnCount < MAX_COLUMNS) {
        columns[(*columnCount)++] = token;
        token = strtok(NULL, ",");
    }
}

float calculateAverage(float *values, int count) {
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return (count > 0) ? (sum / count) : 0.0;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];
    float values[MAX_COLUMNS];
    int columnCount = 0;
    int valueCount;
    
    file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    printf("*********** Data Mining Shock Program ***********\n");
    printf("Reading data from 'data.csv'...\n");

    while (fgets(line, sizeof(line), file)) {
        parseLine(line, columns, &columnCount);

        valueCount = 0;
        for (int i = 0; i < columnCount; i++) {
            if (i > 0) { // Assuming column 0 is a non-numeric identifier
                values[valueCount++] = strtof(columns[i], NULL);
            }
        }

        float average = calculateAverage(values, valueCount);

        printf("Processed line: '%s' => Average: %.2f\n", line, average);
    }

    fclose(file);
    printf("Data processing completed! Your averages await!\n");
    return EXIT_SUCCESS;
}