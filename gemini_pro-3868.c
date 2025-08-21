//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1024

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    int width;
    int height;
    char data[MAX_SIZE][MAX_SIZE];
} qr_code_t;

qr_code_t *qr_code_create(int width, int height) {
    qr_code_t *qr_code = malloc(sizeof(qr_code_t));
    if (qr_code == NULL) {
        return NULL;
    }

    qr_code->width = width;
    qr_code->height = height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            qr_code->data[i][j] = ' ';
        }
    }

    return qr_code;
}

void qr_code_destroy(qr_code_t *qr_code) {
    free(qr_code);
}

bool qr_code_set_bit(qr_code_t *qr_code, int x, int y, bool bit) {
    if (x < 0 || x >= qr_code->width || y < 0 || y >= qr_code->height) {
        return false;
    }

    if (bit) {
        qr_code->data[y][x] = '█';
    } else {
        qr_code->data[y][x] = ' ';
    }

    return true;
}

bool qr_code_get_bit(qr_code_t *qr_code, int x, int y) {
    if (x < 0 || x >= qr_code->width || y < 0 || y >= qr_code->height) {
        return false;
    }

    return qr_code->data[y][x] == '█';
}

void qr_code_print(qr_code_t *qr_code) {
    for (int i = 0; i < qr_code->height; i++) {
        for (int j = 0; j < qr_code->width; j++) {
            printf("%c", qr_code->data[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <width> <height> <data>\n", argv[0]);
        return 1;
    }

    int width = atoi(argv[1]);
    int height = atoi(argv[2]);
    char *data = argv[3];

    qr_code_t *qr_code = qr_code_create(width, height);
    if (qr_code == NULL) {
        printf("Error: could not create QR code.\n");
        return 1;
    }

    // Set the data bits.
    int data_index = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (data_index < strlen(data)) {
                qr_code_set_bit(qr_code, j, i, data[data_index] == '1');
                data_index++;
            }
        }
    }

    // Print the QR code.
    qr_code_print(qr_code);

    // Destroy the QR code.
    qr_code_destroy(qr_code);

    return 0;
}