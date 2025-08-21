//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIDES 6
#define MAX_ROLLS 1000

int main()
{
    int rolls[MAX_ROLLS];
    int i,j,k,l;
    int freq[SIDES]={0};
    int max_freq=0;
    int max_freq_index=0;

    srand(time(NULL));

    for(i=0;i<MAX_ROLLS;i++)
    {
        rolls[i]=rand()%SIDES+1;
    }

    for(i=1;i<=SIDES;i++)
    {
        for(j=0;j<MAX_ROLLS;j++)
        {
            if(rolls[j]==i)
            {
                freq[i]++;
            }
        }
    }

    for(i=1;i<=SIDES;i++)
    {
        if(freq[i]>max_freq)
        {
            max_freq=freq[i];
            max_freq_index=i;
        }
    }

    printf("Total number of rolls: %d\n",MAX_ROLLS);

    printf("Frequency of each number:\n");
    for(i=1;i<=SIDES;i++)
    {
        printf("%d: %d\n",i,freq[i]);
    }

    printf("Number with maximum frequency: %d\n",max_freq_index);

    return 0;
}