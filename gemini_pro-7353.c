//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} str;

int main() {
    char *csv = "1,2,3,4,5\n6,7,8,9,10\n11,12,13,14,15";
    char *row;
    char *col;
    char *p;
    int nrows = 0;
    int ncols = 0;
    int i, j;

    row = strtok(csv, "\n");
    while (row != NULL) {
        nrows++;
        col = strtok(row, ",");
        while (col != NULL) {
            ncols++;
            col = strtok(NULL, ",");
        }
        row = strtok(NULL, "\n");
    }

    str *grid = malloc(nrows * ncols * sizeof(str));

    row = strtok(csv, "\n");
    for (i = 0; i < nrows; i++) {
        col = strtok(row, ",");
        for (j = 0; j < ncols; j++) {
            grid[i * ncols + j].data = col;
            grid[i * ncols + j].len = strlen(col);
            col = strtok(NULL, ",");
        }
        row = strtok(NULL, "\n");
    }

    for (i = 0; i < nrows; i++) {
        for (j = 0; j < ncols; j++) {
            p = grid[i * ncols + j].data;
            printf("%.*s", (int) grid[i * ncols + j].len, p);
            if (j < ncols - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    free(grid);

    return 0;
}