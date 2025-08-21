//Falcon2-11B DATASET v1.0 Category: QR code reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int rows;
    int cols;
    char data[8][8];
} matrix;

void read_qr_code(FILE* fp, matrix* mat) {
    fread(mat->data, sizeof(char), 8 * 8, fp);
    mat->rows = 8;
    mat->cols = 8;
}

void decode_qr_code(matrix* mat) {
    int num_errors = 0;
    int i, j, k;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            int sum = 0;
            for (k = 0; k < 8; k++) {
                sum += mat->data[i][k] * pow(2, k - j - 1);
            }
            if (sum!= mat->data[i][j]) {
                num_errors++;
                printf("Error at position (%d, %d): %d!= %d\n", i, j, sum, mat->data[i][j]);
            }
        }
    }
    if (num_errors == 0) {
        printf("QR code decoded successfully\n");
    } else {
        printf("QR code decoded with %d errors\n", num_errors);
    }
}

int main() {
    FILE* fp = fopen("qr_code.txt", "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    matrix mat;
    read_qr_code(fp, &mat);
    decode_qr_code(&mat);
    fclose(fp);
    return 0;
}