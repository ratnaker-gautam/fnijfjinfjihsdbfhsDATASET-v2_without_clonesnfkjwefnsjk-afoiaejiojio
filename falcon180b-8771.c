//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 100
#define MAX_CSV_SIZE 1000000

// Function to split a string into an array of strings using delimiter
void split(char *str, char delimiter, char **tokens) {
    char *token = strtok(str, delimiter);
    int count = 0;

    while(token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }

    tokens[count] = NULL;
}

// Function to read CSV file and store data in 2D array
int read_csv(char *filename, char **data, int rows, int cols) {
    FILE *fp;
    char line[MAX_CSV_SIZE];
    char delimiter = ',';
    int count = 0;

    fp = fopen(filename, "r");

    if(fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    while(fgets(line, MAX_CSV_SIZE, fp)!= NULL) {
        if(count >= rows) {
            printf("Error: CSV file has more than %d rows\n", rows);
            fclose(fp);
            return 1;
        }

        char *token;
        split(line, delimiter, &token);

        for(int i = 0; i < cols; i++) {
            if(i >= strlen(token)) {
                printf("Error: CSV file has less than %d columns\n", cols);
                fclose(fp);
                return 1;
            }

            data[count][i] = token[i];
        }

        count++;
    }

    fclose(fp);
    return 0;
}

// Function to print 2D array
void print_array(char **data, int rows, int cols) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("%s ", data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char **data;
    int rows = 0, cols = 0;

    // Read CSV file
    read_csv("example.csv", data, rows, cols);

    // Print CSV data
    printf("CSV Data:\n");
    print_array(data, rows, cols);

    return 0;
}