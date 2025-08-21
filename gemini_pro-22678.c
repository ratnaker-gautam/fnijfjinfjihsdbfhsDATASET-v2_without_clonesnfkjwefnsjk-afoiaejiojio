//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
// A tragic tale of matrix love

#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet's matrices
int romeo[3][3], juliet[3][3];

// The balcony for their meeting
int balcony[3][3];

// The Friar's helper function
void union_love(int matrix1[3][3], int matrix2[3][3], int balcony[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            balcony[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// The Apothecary's helper function
void poison_love(int matrix[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matrix[i][j] *= -1;
        }
    }
}

int main() {
    // Romeo and Juliet's initial matrices
    printf("Romeo's matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            romeo[i][j] = rand() % 10;
            printf("%d ", romeo[i][j]);
        }
        printf("\n");
    }

    printf("\nJuliet's matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            juliet[i][j] = rand() % 10;
            printf("%d ", juliet[i][j]);
        }
        printf("\n");
    }

    // Their tragic meeting
    union_love(romeo, juliet, balcony);

    // The Friar's attempt to reconcile
    printf("\nThe Friar's reconciliation:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", balcony[i][j]);
        }
        printf("\n");
    }

    // The Apothecary's fatal potion
    poison_love(balcony);

    // The tragic end
    printf("\nThe tragic end:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", balcony[i][j]);
        }
        printf("\n");
    }

    return 0;
}