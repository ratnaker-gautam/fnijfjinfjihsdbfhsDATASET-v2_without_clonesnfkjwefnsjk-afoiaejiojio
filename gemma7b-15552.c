//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256

typedef struct qr_code {
    int **data;
    int rows;
    int cols;
} qr_code_t;

qr_code_t* qr_code_generate(char* str) {
    qr_code_t* qr_code = malloc(sizeof(qr_code_t));
    qr_code->rows = (int)ceil(strlen(str) / MAX_SIZE) + 1;
    qr_code->cols = MAX_SIZE;
    qr_code->data = malloc(qr_code->rows * qr_code->cols * sizeof(int));

    int i = 0;
    for (qr_code->rows = 0; qr_code->rows < qr_code->rows; qr_code->rows++) {
        for (qr_code->cols = 0; qr_code->cols < qr_code->cols; qr_code->cols++) {
            qr_code->data[i] = 0;
            i++;
        }
    }

    int k = 0;
    for (int r = 0; r < qr_code->rows; r++) {
        for (int c = 0; c < qr_code->cols; c++) {
            if (str[k] != '\0') {
                qr_code->data[k] = (str[k] - 'a') % 2;
            } else {
                qr_code->data[k] = 0;
            }
            k++;
        }
    }

    return qr_code;
}

int main() {
    char str[] = "Hello, world!";
    qr_code_t* qr_code = qr_code_generate(str);

    printf("QR code:\n");
    for (int r = 0; r < qr_code->rows; r++) {
        for (int c = 0; c < qr_code->cols; c++) {
            printf("%d ", qr_code->data[r * qr_code->cols + c]);
        }
        printf("\n");
    }

    free(qr_code->data);
    free(qr_code);

    return 0;
}