//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: inquisitive
#include<stdio.h>
#include<stdlib.h>

int main()
{
    int n;
    printf("Enter the size of matrix: ");
    scanf("%d", &n);
    int matrix[n][n];
    printf("Enter the elements of the matrix:\n");
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            scanf("%d", &matrix[i][j]);
        }
    }
    int m=n;
    int k=0;
    int temp[m];
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            if(matrix[i][j]==0)
            {
                for(int l=0; l<n; l++)
                {
                    if(matrix[i][l]!=0)
                    {
                        temp[k]=matrix[i][l];
                        k++;
                    }
                }
                for(int l=0; l<n; l++)
                {
                    matrix[i][l]=0;
                }
                matrix[i][k-1]=1;
            }
        }
    }
    printf("The resulting matrix is:\n");
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }
    return 0;
}