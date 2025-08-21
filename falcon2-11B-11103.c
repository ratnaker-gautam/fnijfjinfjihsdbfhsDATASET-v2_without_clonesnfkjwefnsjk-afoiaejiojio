//Falcon2-11B DATASET v1.0 Category: QR code generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_ROWS 15
#define MAX_COLS 15
#define ROWS 6
#define COLS 6

typedef struct {
    int rows;
    int cols;
    int data[MAX_ROWS][MAX_COLS];
} matrix;

matrix generateQRCode(int rows, int cols, int data[][MAX_COLS]) {
    matrix matrix1;
    matrix matrix2;
    matrix matrix3;
    matrix matrix4;
    matrix matrix5;
    matrix matrix6;

    matrix1.rows = rows;
    matrix1.cols = cols;

    for (int i = 0; i < matrix1.rows; i++) {
        for (int j = 0; j < matrix1.cols; j++) {
            matrix1.data[i][j] = data[i][j];
        }
    }

    matrix2.rows = matrix1.rows - 1;
    matrix2.cols = matrix1.cols - 1;

    for (int i = 0; i < matrix2.rows; i++) {
        for (int j = 0; j < matrix2.cols; j++) {
            matrix2.data[i][j] = matrix1.data[i][j + 1];
        }
    }

    matrix3.rows = matrix1.rows - 1;
    matrix3.cols = matrix1.cols - 1;

    for (int i = 0; i < matrix3.rows; i++) {
        for (int j = 0; j < matrix3.cols; j++) {
            matrix3.data[i][j] = matrix1.data[i + 1][j];
        }
    }

    matrix4.rows = matrix1.rows - 1;
    matrix4.cols = matrix1.cols - 1;

    for (int i = 0; i < matrix4.rows; i++) {
        for (int j = 0; j < matrix4.cols; j++) {
            matrix4.data[i][j] = matrix1.data[i + 1][j + 1];
        }
    }

    matrix5.rows = matrix1.rows - 1;
    matrix5.cols = matrix1.cols - 1;

    for (int i = 0; i < matrix5.rows; i++) {
        for (int j = 0; j < matrix5.cols; j++) {
            matrix5.data[i][j] = matrix1.data[i + 1][j + 1];
        }
    }

    matrix6.rows = matrix1.rows - 1;
    matrix6.cols = matrix1.cols - 1;

    for (int i = 0; i < matrix6.rows; i++) {
        for (int j = 0; j < matrix6.cols; j++) {
            matrix6.data[i][j] = matrix1.data[i + 1][j + 1];
        }
    }

    return matrix6;
}

int main() {
    int rows = ROWS;
    int cols = COLS;
    int data[][MAX_COLS] = {{0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0}};

    matrix qrCode = generateQRCode(rows, cols, data);

    printf("QR Code:\n");
    for (int i = 0; i < qrCode.rows; i++) {
        for (int j = 0; j < qrCode.cols; j++) {
            printf("%d ", qrCode.data[i][j]);
        }
        printf("\n");
    }

    return 0;
}