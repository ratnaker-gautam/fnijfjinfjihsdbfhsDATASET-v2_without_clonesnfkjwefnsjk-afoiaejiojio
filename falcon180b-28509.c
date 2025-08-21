//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void random_matrix(int mat[][COL]) {
    int i, j;
    srand(time(NULL));
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int mat[][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int mat1[ROW][COL], mat2[ROW][COL], res[ROW][COL];

    random_matrix(mat1);
    random_matrix(mat2);

    printf("Matrix 1:\n");
    print_matrix(mat1);

    printf("Matrix 2:\n");
    print_matrix(mat2);

    int sum = 0;
    for(int i=0; i<ROW; i++) {
        for(int j=0; j<COL; j++) {
            res[i][j] = mat1[i][j] + mat2[i][j];
            sum += res[i][j];
        }
    }

    printf("Sum of elements in the resultant matrix: %d\n", sum);

    printf("Resultant Matrix:\n");
    print_matrix(res);

    return 0;
}