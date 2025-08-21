//Falcon-180B DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_DATA_LEN 1000

typedef struct {
    int rows;
    int cols;
    char data[MAX_DATA_LEN];
} Data;

void read_data_file(char *filename, Data *data) {
    FILE *fp;
    char line[MAX_DATA_LEN];
    int row = 0;
    int col = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_DATA_LEN, fp)!= NULL) {
        if (row == MAX_ROWS) {
            printf("Error: Maximum number of rows (%d) exceeded.\n", MAX_ROWS);
            exit(1);
        }
        if (col == MAX_COLS) {
            printf("Error: Maximum number of columns (%d) exceeded.\n", MAX_COLS);
            exit(1);
        }
        strcat(data->data, line);
        row++;
        col += strlen(line);
    }

    data->rows = row;
    data->cols = col;

    fclose(fp);
}

void count_words(Data *data, char *word) {
    char *token;
    int count = 0;

    token = strtok(data->data, " ");
    while (token!= NULL) {
        if (strcmp(token, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ");
    }

    printf("Number of occurrences of '%s': %d\n", word, count);
}

int main(int argc, char *argv[]) {
    Data data;
    char word[MAX_DATA_LEN];

    if (argc!= 3) {
        printf("Usage: %s <data_file> <word>\n", argv[0]);
        exit(1);
    }

    strcpy(data.data, "");
    read_data_file(argv[1], &data);
    strcpy(word, argv[2]);

    count_words(&data, word);

    return 0;
}