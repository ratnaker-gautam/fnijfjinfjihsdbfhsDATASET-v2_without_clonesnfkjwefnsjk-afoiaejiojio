//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: active
#include<stdio.h>
#include<math.h>

int main()
{
    int matrix[3][3] = { {1,2,3}, {4,5,6}, {7,8,9} };
    int i,j;
    printf("Initial Matrix:\n");
    for(i=0; i<3; i++)
    {
        for(j=0; j<3; j++)
        {
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }

    printf("\nTransposed Matrix:\n");
    for(i=0; i<3; i++)
    {
        for(j=0; j<3; j++)
        {
            matrix[j][i] = matrix[i][j];
        }
    }

    for(i=0; i<3; i++)
    {
        for(j=0; j<3; j++)
        {
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }

    printf("\nDiagonal Matrix:\n");
    for(i=0; i<3; i++)
    {
        matrix[i][i] = matrix[i][i] * matrix[i][i];
    }

    for(i=0; i<3; i++)
    {
        for(j=0; j<3; j++)
        {
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}