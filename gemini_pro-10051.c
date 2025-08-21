//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define SIZE WIDTH * HEIGHT
#define MAX_DATA_SIZE 50

typedef struct {
    unsigned char data[MAX_DATA_SIZE + 1];
    int size;
} Data;

typedef struct {
    char code[SIZE + 1];
    int size;
} Code;

Data init_data(char *data) {
    Data d;
    strcpy(d.data, data);
    d.size = strlen(data);
    return d;
}

Code init_code(char *code) {
    Code c;
    strcpy(c.code, code);
    c.size = strlen(code);
    return c;
}

void print_data(Data d) {
    for (int i = 0; i < d.size; i++) {
        printf("%c", d.data[i]);
    }
    printf("\n");
}

void print_code(Code c) {
    for (int i = 0; i < c.size; i++) {
        printf("%c", c.code[i]);
    }
    printf("\n");
}

Code generate_code(Data d) {
    Code c;
    int i, j, k, l;
    int n = d.size;
    int m = (int)ceil(log2(n)) + 1;
    int p[m];
    int q[m];
    int a[m][WIDTH];
    int b[m][WIDTH];
    int t[WIDTH][HEIGHT];
    int v[WIDTH][HEIGHT];
    int u[WIDTH][HEIGHT];

    // Calculate the Reed-Solomon error correction code coefficients
    for (i = 0; i < m; i++) {
        p[i] = rand() % 256;
        q[i] = rand() % 256;
    }

    // Calculate the data matrix
    for (i = 0; i < m; i++) {
        for (j = 0; j < WIDTH; j++) {
            a[i][j] = 0;
            b[i][j] = 0;
        }
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            a[j][i % WIDTH] |= (d.data[i] >> j) & 1;
        }
    }

    for (i = 0; i < m; i++) {
        for (j = 0; j < WIDTH; j++) {
            b[i][j] = a[i][j];
        }
    }

    for (i = 0; i < m; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < m; k++) {
                a[i][j] ^= b[k][j] * p[i - k];
            }
        }
    }

    for (i = 0; i < m; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < m; k++) {
                b[i][j] ^= a[k][j] * q[i - k];
            }
        }
    }

    // Calculate the timing pattern
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            t[i][j] = (i + j) % 2;
        }
    }

    // Calculate the version information pattern
    int v1 = 4 * (n + 32) + (m - 2);
    int v2 = 0;
    for (i = 0; i < 6; i++) {
        v2 |= (v1 >> i) & 1;
        v2 |= ((v1 >> (12 - i)) & 1) << (i + 6);
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            v[i][j] = (i < 6 && j >= 8 && i + j == 11) || (i >= 8 && j < 6 && i == j - 2) || (j >= HEIGHT - 8 && i + j == HEIGHT - 15) || (i >= WIDTH - 8 && j + i == WIDTH + HEIGHT - 19) || (i + j == WIDTH + HEIGHT - 8 && i < 6 && j < 6) || (j + i == HEIGHT + WIDTH - 19 && i >= WIDTH - 6 && j < 6) || (i + j == WIDTH + HEIGHT - 8 && i >= WIDTH - 6 && j >= HEIGHT - 6) || (j + i == HEIGHT + WIDTH - 19 && i < 6 && j >= HEIGHT - 6) || (i + j == WIDTH + HEIGHT - 8 && i < WIDTH / 2 && j >= HEIGHT - 6) || (j + i == HEIGHT + WIDTH - 19 && i >= WIDTH / 2 && j < WIDTH / 2) || (i + j == HEIGHT + WIDTH - 8 && i >= WIDTH - 6 && j < HEIGHT / 2) || (j + i == HEIGHT + WIDTH - 19 && i < WIDTH / 2 && j >= HEIGHT / 2);
            u[i][j] = (i + j) % 2 ^ v2;
        }
    }

    // Calculate the data cells
    int d1 = 0;
    int d2 = 0;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (t[i][j] == 0 && v[i][j] == 0 && u[i][j] == 0) {
                if (d1 < n) {
                    c.code[d1] = (d.data[d1] >> d2) & 1;
                    d2++;
                    if (d2 == 8) {
                        d2 = 0;
                        d1++;
                    }
                } else {
                    c.code[d1] = 0;
                }
            }
        }
    }

    c.size = d1;

    return c;
}

int main() {
    Data d = init_data("Hello, world!");
    Code c = generate_code(d);
    print_data(d);
    print_code(c);
    return 0;
}