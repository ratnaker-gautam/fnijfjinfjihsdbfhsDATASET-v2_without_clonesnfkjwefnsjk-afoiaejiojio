//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_LINE_LENGTH 10000
#define DELIMITER ','

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} CSV;

CSV *csv_init() {
    CSV *csv = (CSV *)malloc(sizeof(CSV));
    csv->num_rows = 0;
    csv->num_cols = 0;
    csv->data = (char **)malloc(MAX_ROWS * sizeof(char *));
    for (int i = 0; i < MAX_ROWS; i++) {
        csv->data[i] = (char *)malloc(MAX_LINE_LENGTH * sizeof(char));
    }
    return csv;
}

void csv_free(CSV *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

void csv_read_file(CSV *csv, FILE *fp) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        csv_parse_line(csv, line);
    }
}

void csv_parse_line(CSV *csv, char *line) {
    char *token = strtok(line, DELIMITER);
    int col = 0;
    while (token!= NULL) {
        int row = csv->num_rows;
        if (row >= MAX_ROWS) {
            printf("Error: Maximum number of rows exceeded.\n");
            exit(1);
        }
        int len = strlen(token);
        if (len > MAX_LINE_LENGTH) {
            printf("Error: Maximum line length exceeded.\n");
            exit(1);
        }
        csv->data[row][col] = token;
        col++;
        token = strtok(NULL, DELIMITER);
        csv->num_rows++;
        if (csv->num_rows > csv->num_cols) {
            csv->num_cols = csv->num_rows;
        }
    }
}

void csv_print_data(CSV *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    CSV *csv = csv_init();
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }
    csv_read_file(csv, fp);
    fclose(fp);
    csv_print_data(csv);
    csv_free(csv);
    return 0;
}