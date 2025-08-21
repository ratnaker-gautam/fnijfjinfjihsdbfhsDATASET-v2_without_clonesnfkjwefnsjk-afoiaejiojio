//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define BLACK 0
#define WHITE 1
#define FILE_NAME "qrcode.png"

void draw_module(int x, int y, int color) {
    if (color == BLACK) {
        printf("#");
    } else {
        printf(" ");
    }
}

void draw_qrcode(int **data, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            draw_module(j * 4, i * 4, data[i][j]);
        }
    }
}

void generate_qrcode(char *input) {
    int len = strlen(input);
    int size = len * 8 + 17;
    int **data = (int **)malloc(sizeof(int *) * size);
    for (int i = 0; i < size; i++) {
        data[i] = (int *)malloc(sizeof(int) * size);
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            data[i][j] = WHITE;
        }
    }
    int pos = 0;
    for (int i = 0; i < len; i++) {
        int val = input[i] - '0' - 1;
        for (int j = 0; j < 6; j++) {
            if (val & 1) {
                pos += 4;
                data[pos / 4][pos % 4] = BLACK;
            }
            val >>= 1;
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            draw_module(j * 4, i * 4, data[i][j]);
        }
    }
    save_qrcode(data, size);
}

void save_qrcode(int **data, int size) {
    FILE *fp = fopen(FILE_NAME, "wb");
    fwrite(data[0], sizeof(int), size, fp);
    fclose(fp);
}

int main() {
    char input[100];
    printf("Enter input text: ");
    scanf("%s", input);
    generate_qrcode(input);
    return 0;
}