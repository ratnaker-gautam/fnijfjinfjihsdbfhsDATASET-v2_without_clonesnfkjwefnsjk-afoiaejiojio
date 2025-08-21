//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW 1000
#define MAX_COL 1000

typedef struct {
    char **data;
    int row;
    int col;
} CSV;

CSV *csv_create(void) {
    CSV *csv = (CSV *) malloc(sizeof(CSV));
    csv->data = (char **) calloc(MAX_ROW, sizeof(char *));
    csv->row = 0;
    csv->col = 0;
    return csv;
}

void csv_destroy(CSV *csv) {
    int i;
    for (i = 0; i < csv->row; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

void csv_read(CSV *csv, FILE *fp) {
    char ch;
    char *line = NULL;
    size_t len = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '\n') {
            csv->data[csv->row] = line;
            csv->row++;
            csv->col = 0;
            line = NULL;
        } else if (ch == ',') {
            csv->data[csv->row][csv->col] = '\0';
            csv->col++;
        } else {
            if (line == NULL) {
                line = malloc(len + 1);
                strncpy(line, "", len);
            } else {
                line = realloc(line, len + 1);
            }
            line[len++] = ch;
        }
    }
    if (line!= NULL) {
        csv->data[csv->row] = line;
        csv->row++;
        csv->col = 0;
    }
}

void csv_print(CSV *csv) {
    int i, j;
    for (i = 0; i < csv->row; i++) {
        for (j = 0; j < csv->col; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    CSV *csv;
    fp = fopen("example.csv", "r");
    csv = csv_create();
    csv_read(csv, fp);
    csv_print(csv);
    csv_destroy(csv);
    fclose(fp);
    return 0;
}