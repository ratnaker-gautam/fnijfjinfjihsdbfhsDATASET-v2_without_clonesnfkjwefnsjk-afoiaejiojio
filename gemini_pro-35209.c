//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Our star-crossed lovers
int Montague[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

int Capulet[3][3] = {
    {10, 11, 12},
    {13, 14, 15},
    {16, 17, 18}
};

// A secret rendezvous
void MatrixMultiply(int Romeo[][3], int Juliet[][3]) {
    int LoveChild[3][3];

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            LoveChild[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                LoveChild[i][j] += Romeo[i][k] * Juliet[k][j];
            }
        }
    }

    // Display their forbidden union
    printf("Lo! The fruit of their forbidden love:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", LoveChild[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity,\n");
    printf("In fair Verona, where we lay our scene,\n");
    printf("From ancient grudge break to new mutiny,\n");

    // Their love is forbidden, but we shall witness it anyway
    MatrixMultiply(Montague, Capulet);

    return 0;
}