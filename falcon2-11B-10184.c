//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void delay(int time) {
    clock_t start, end;
    start = clock();
    end = start + time;
    while (clock() < end) {}
}

void drawLine(int x1, int y1, int x2, int y2) {
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+");
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+");
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+");
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+");
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+---+\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("| ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("| ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("| ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("| ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("|\n");
    printf(" ");
    for (int i = 0; i < 50; i++) {
        printf(" ");
    }
    printf("+---+\n");
}

int main() {
    int resistance1 = 1000;
    int resistance2 = 2000;
    int voltage = 9;
    int current = voltage / resistance1;

    while (1) {
        drawLine(0, 0, 50, 0);
        drawLine(0, 50, 50, 50);
        drawLine(50, 50, 100, 0);
        drawLine(50, 0, 100, 50);
        drawLine(100, 0, 150, 0);
        drawLine(100, 50, 150, 50);
        drawLine(150, 50, 200, 0);
        drawLine(150, 0, 200, 50);

        delay(10);

        drawLine(0, 0, 50, 0);
        drawLine(0, 50, 50, 50);
        drawLine(50, 50, 100, 0);
        drawLine(50, 0, 100, 50);
        drawLine(100, 0, 150, 0);
        drawLine(100, 50, 150, 50);
        drawLine(150, 50, 200, 0);
        drawLine(150, 0, 200, 50);

        delay(10);

        drawLine(0, 0, 50, 0);
        drawLine(0, 50, 50, 50);
        drawLine(50, 50, 100, 0);
        drawLine(50, 0, 100, 50);
        drawLine(100, 0, 150, 0);
        drawLine(100, 50, 150, 50);
        drawLine(150, 50, 200, 0);
        drawLine(150, 0, 200, 50);

        delay(10);

        drawLine(0, 0, 50, 0);
        drawLine(0, 50, 50, 50);
        drawLine(50, 50, 100, 0);
        drawLine(50, 0, 100, 50);
        drawLine(100, 0, 150, 0);
        drawLine(100, 50, 150, 50);
        drawLine(150, 50, 200, 0);
        drawLine(150, 0, 200, 50);

        delay(10);

        drawLine(0, 0, 50, 0);
        drawLine(0, 50, 50, 50);
        drawLine(50, 50, 100, 0);
        drawLine(50, 0, 100, 50);
        drawLine(100, 0, 150, 0);
        drawLine(100, 50, 150, 50);
        drawLine(150, 50, 200, 0);
        drawLine(150, 0, 200, 50);

        delay(10);
    }

    return 0;
}