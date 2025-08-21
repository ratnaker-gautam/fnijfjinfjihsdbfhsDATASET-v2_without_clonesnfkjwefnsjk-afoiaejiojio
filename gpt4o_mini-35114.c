//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_COLS 10
#define MAX_LENGTH 100

// Function Prototypes
void read_csv(const char *filename, double data[MAX_LINES][MAX_COLS], int *rowCount, int *colCount);
void calculate_statistics(double data[MAX_LINES][MAX_COLS], int rowCount, int colCount, double averages[], double maxes[], double mins[]);
void print_statistics(double averages[], double maxes[], double mins[], int colCount);

int main() {
    double data[MAX_LINES][MAX_COLS] = {0};
    int rowCount = 0, colCount = 0;
    double averages[MAX_COLS] = {0}, maxes[MAX_COLS] = {0}, mins[MAX_COLS] = {0};

    // Change "data.csv" to your actual CSV file path
    const char* filename = "data.csv";

    // Read the CSV file
    read_csv(filename, data, &rowCount, &colCount);
    
    printf("CSV Data Read. Rows: %d, Columns: %d\n", rowCount, colCount);
    
    // Calculate statistics
    calculate_statistics(data, rowCount, colCount, averages, maxes, mins);
    
    // Print statistics
    print_statistics(averages, maxes, mins, colCount);
    
    return 0;
}

void read_csv(const char *filename, double data[MAX_LINES][MAX_COLS], int *rowCount, int *colCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LENGTH];
    *rowCount = 0;
    *colCount = 0;

    while (fgets(line, sizeof(line), file) && *rowCount < MAX_LINES) {
        char *token;
        int colIndex = 0;
        
        token = strtok(line, ",");
        while (token && colIndex < MAX_COLS) {
            data[*rowCount][colIndex++] = atof(token);
            token = strtok(NULL, ",");
        }

        *colCount = colIndex > *colCount ? colIndex : *colCount;
        (*rowCount)++;
    }
    
    fclose(file);
}

void calculate_statistics(double data[MAX_LINES][MAX_COLS], int rowCount, int colCount, double averages[], double maxes[], double mins[]) {
    for (int col = 0; col < colCount; col++) {
        double sum = 0;
        maxes[col] = -__DBL_MAX__;
        mins[col] = __DBL_MAX__;
        
        for (int row = 0; row < rowCount; row++) {
            sum += data[row][col];
            if (data[row][col] > maxes[col]) {
                maxes[col] = data[row][col];
            }
            if (data[row][col] < mins[col]) {
                mins[col] = data[row][col];
            }
        }
        
        averages[col] = sum / rowCount;
    }
}

void print_statistics(double averages[], double maxes[], double mins[], int colCount) {
    printf("Column Statistics:\n");
    for (int col = 0; col < colCount; col++) {
        printf("Column %d: Average = %.2f, Max = %.2f, Min = %.2f\n", col + 1, averages[col], maxes[col], mins[col]);
    }
}