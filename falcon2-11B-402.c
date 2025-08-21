//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Point;

int main(int argc, char** argv) {
    Point p1, p2, p3;
    p1.x = 0;
    p1.y = 0;
    p2.x = 5;
    p2.y = 0;
    p3.x = 5;
    p3.y = 5;

    int wire1[6] = {0, 1, 0, 1, 1, 0};
    int wire2[6] = {1, 1, 0, 1, 0, 1};
    int wire3[6] = {1, 0, 1, 0, 1, 1};
    int wire4[6] = {1, 1, 1, 0, 0, 1};
    int wire5[6] = {1, 1, 1, 1, 1, 1};
    int wire6[6] = {1, 1, 1, 1, 1, 0};

    printf("Circuit 1: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire1[i]);
    }
    printf("\n");
    printf("Circuit 2: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire2[i]);
    }
    printf("\n");
    printf("Circuit 3: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire3[i]);
    }
    printf("\n");
    printf("Circuit 4: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire4[i]);
    }
    printf("\n");
    printf("Circuit 5: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire5[i]);
    }
    printf("\n");
    printf("Circuit 6: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", wire6[i]);
    }
    printf("\n");

    int output = 0;
    for (int i = 0; i < 6; i++) {
        output |= (wire1[i] & wire2[i]) | (wire1[i] & wire3[i]) | (wire1[i] & wire4[i]) | (wire1[i] & wire5[i]) | (wire1[i] & wire6[i]);
    }
    printf("Output: %d\n", output);

    return 0;
}