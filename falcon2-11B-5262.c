//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
int main()
{
    // Generate a random number between 1 and 6
    int num=rand()%6+1;
    
    // If the random number is 1, print a single star
    if(num==1)
    {
        printf("*");
        printf("\n");
    }
    // If the random number is 2, print a space followed by a single star
    else if(num==2)
    {
        printf(" ");
        printf("*");
        printf("\n");
    }
    // If the random number is 3, print two stars
    else if(num==3)
    {
        printf("*");
        printf("*");
        printf("\n");
    }
    // If the random number is 4, print a space followed by two stars
    else if(num==4)
    {
        printf(" ");
        printf("*");
        printf("*");
        printf("\n");
    }
    // If the random number is 5, print three stars
    else if(num==5)
    {
        printf("*");
        printf("*");
        printf("*");
        printf("\n");
    }
    // If the random number is 6, print a space followed by three stars
    else if(num==6)
    {
        printf("*");
        printf(" ");
        printf("*");
        printf("\n");
    }
    
    // End the program
    return 0;
}