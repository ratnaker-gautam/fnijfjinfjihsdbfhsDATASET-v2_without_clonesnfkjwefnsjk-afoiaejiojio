//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>

//Define the dimensions of the pattern
#define ROWS 20
#define COLS 30

//Function to print the pattern
void printPattern(int row, int col)
{
    //Variables to keep track of the pattern
    int i, j, k, l;

    //Variables to keep track of the current position
    int x = 0, y = 0;

    //Loop through each row
    for(i = 0; i < row; i++)
    {
        //Loop through each column
        for(j = 0; j < col; j++)
        {
            //Check if the current position is part of the pattern
            if(i >= 0 && i < ROWS && j >= 0 && j < COLS)
            {
                //Calculate the position of the pattern
                k = i * COLS + j;

                //Calculate the color of the pattern
                l = k % 2 == 0? 1 : 0;

                //Print the pattern
                printf("\x1b[38;5;%dm  ", l + 30);
            }
            else
            {
                //Print a blank space
                printf(" ");
            }

            //Move to the next position
            x++;

            //Check if the end of the line has been reached
            if(x == col)
            {
                x = 0;
                y++;
            }
        }

        //Move to the next line
        printf("\n");
    }
}

//Main function
int main()
{
    //Call the function to print the pattern
    printPattern(ROWS, COLS);

    return 0;
}