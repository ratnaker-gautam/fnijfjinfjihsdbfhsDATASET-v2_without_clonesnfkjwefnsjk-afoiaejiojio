//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Our star-crossed lovers
int Romeo[3][3] = {
    {1,  2,  3},
    {4,  5,  6},
    {7,  8,  9}
};

int Juliet[3][3] = {
    {10, 11, 12},
    {13, 14, 15},
    {16, 17, 18}
};

// The tragic fusion of their love
int Love[3][3];

int main() {
    // The prologue
    printf("\nRomeo and Juliet, a tale of star-crossed love\n");
    printf("----------------------------------------------\n\n");

    // Act I: The meeting
    printf("Romeo:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", Romeo[i][j]);
        }
        printf("\n");
    }

    printf("\nJuliet:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", Juliet[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    // Act II: The forbidden love
    // The Montagues and Capulets do not approve
    printf("The Montagues and Capulets forbid their love\n");
    printf("------------------------------------------\n\n");

    // Act III: The tragic encounter
    // Romeo and Juliet take their own lives
    printf("Romeo: Oh, my Juliet\n");
    printf("Juliet: Oh, my Romeo\n");
    printf("---------------------\n\n");

    // Act IV: The aftermath
    // The families reconcile
    printf("The Montagues and Capulets reconcile\n");
    printf("-------------------------------------\n\n");

    // Epilogue
    printf("From forth the fatal loins of these two foes\n");
    printf("A pair of star-crossed lovers take their life\n");
    printf("--------------------------------------------\n\n");

    return 0;
}