//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include<stdio.h>

int main()
{
    int matrix[10][10] = {
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0}
    };
    
    int row = 0;
    int col = 0;
    int diagonal1 = 0;
    int diagonal2 = 0;
    int bingos = 0;
    
    while (bingos < 5)
    {
        printf("Row %d, Column %d\n", row, col);
        printf("---------------------------------\n");
        
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        
        if (matrix[row][col] == 0)
        {
            matrix[row][col] = 1;
            if (row == col)
            {
                diagonal1++;
            }
            if (row + col == 9)
            {
                diagonal2++;
            }
            bingos++;
        }
        
        col++;
        if (col == 10)
        {
            col = 0;
            row++;
        }
    }
    
    if (bingos == 5)
    {
        printf("Bingo!\n");
    }
    else
    {
        printf("No bingo\n");
    }
    
    return 0;
}