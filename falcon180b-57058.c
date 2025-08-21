//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int matrix[ROWS][COLS];
    int i,j;

    //initialize matrix with random values
    srand(time(NULL));
    for(i=0;i<ROWS;i++) {
        for(j=0;j<COLS;j++) {
            matrix[i][j] = rand()%100;
        }
    }

    //print matrix
    printf("Matrix:\n");
    for(i=0;i<ROWS;i++) {
        for(j=0;j<COLS;j++) {
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }

    //sum of rows
    printf("\nSum of Rows:\n");
    for(i=0;i<ROWS;i++) {
        int sum=0;
        for(j=0;j<COLS;j++) {
            sum+=matrix[i][j];
        }
        printf("%d ",sum);
    }
    printf("\n");

    //sum of columns
    printf("Sum of Columns:\n");
    for(j=0;j<COLS;j++) {
        int sum=0;
        for(i=0;i<ROWS;i++) {
            sum+=matrix[i][j];
        }
        printf("%d ",sum);
    }
    printf("\n");

    //transpose of matrix
    printf("Transpose of Matrix:\n");
    int transpose[COLS][ROWS];
    for(i=0;i<ROWS;i++) {
        for(j=0;j<COLS;j++) {
            transpose[j][i] = matrix[i][j];
        }
    }
    for(i=0;i<COLS;i++) {
        for(j=0;j<ROWS;j++) {
            printf("%d ",transpose[i][j]);
        }
        printf("\n");
    }

    return 0;
}