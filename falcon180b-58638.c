//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"
#define RESET "\033[0m"

void drawQRCode(int data[], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if ((data[i] >> j) & 1) {
                printf(BLACK);
            } else {
                printf(WHITE);
            }
        }
        printf("\n");
    }
}

void generateQRCode(int data[], int size) {
    int mask = 1;
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if ((data[i] >> j) & 1) {
                printf(RED);
            } else {
                printf(WHITE);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int size = HEIGHT * WIDTH;
    int data[size];
    int i, j;
    for (i = 0; i < size; i++) {
        data[i] = rand() % 2;
    }
    drawQRCode(data, size);
    generateQRCode(data, size);
    return 0;
}