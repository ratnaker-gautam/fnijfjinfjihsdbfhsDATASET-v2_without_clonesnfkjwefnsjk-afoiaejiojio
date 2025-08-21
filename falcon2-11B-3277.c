//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    // creating a 2D array of size 50*50
    int arr[50][50];
    for(int i=0; i<50; i++)
    {
        for(int j=0; j<50; j++)
        {
            // randomly assign values of 0 or 1 to each element of the array
            arr[i][j] = rand() % 2;
        }
    }
    
    // percolation process
    int water_level = 0;
    while(water_level < 25)
    {
        // check if there is a "hole" in the array
        int i = rand() % 50;
        int j = rand() % 50;
        if(arr[i][j] == 0)
        {
            // if there is a hole, fill it with water
            arr[i][j] = 1;
            water_level++;
        }
    }
    
    // check if there is a "percolation"
    int count = 0;
    for(int i=0; i<50; i++)
    {
        for(int j=0; j<50; j++)
        {
            if(arr[i][j] == 1)
            {
                count++;
            }
        }
    }
    
    if(count >= 25)
    {
        printf("There is a percolation!\n");
    }
    else
    {
        printf("No percolation.\n");
    }
    
    return 0;
}