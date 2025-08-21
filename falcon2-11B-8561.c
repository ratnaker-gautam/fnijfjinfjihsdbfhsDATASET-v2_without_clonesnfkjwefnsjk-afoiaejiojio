//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: careful
#include<stdio.h>

int main()
{
    //setting the size of the pattern
    int size = 10;
    int row = 0;
    int column = 1;
    int i,j;

    //outer loop to control number of rows
    for(i=1; i<=size; i++)
    {
        //inner loop to control number of columns
        for(j=1; j<=size; j++)
        {
            //checks if it's a even row
            if(row%2 == 0)
            {
                //prints the pattern for even rows
                if(j%2 == 0)
                {
                    printf(" ");
                }
                else
                {
                    printf("#");
                }
            }
            //checks if it's an odd row
            else
            {
                //prints the pattern for odd rows
                if(j%2 == 0)
                {
                    printf("#");
                }
                else
                {
                    printf(" ");
                }
            }

            //move to next column
            if(j!= size)
            {
                printf(" ");
            }
            else
            {
                //move to next row
                row++;
            }

            //move to next column
            if(j!= size)
            {
                printf(" ");
            }
            else
            {
                //move to next row
                row--;
            }
        }

        //move to next row
        printf("\n");
    }
    return 0;
}