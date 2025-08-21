//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: peaceful
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

int main()
{
    //Create an array of strings
    char *arr[5] = {"Peace", "Love", "Hope", "Joy", "Harmony"};
    int len = sizeof(arr)/sizeof(arr[0]);

    //Printing the array
    for(int i = 0; i < len; i++)
    {
        printf("%s ", arr[i]);
    }
    printf("\n");

    //Reverse the strings in the array
    for(int i = 0; i < len; i++)
    {
        char *temp = arr[i];
        arr[i] = arr[len - 1 - i];
        arr[len - 1 - i] = temp;
    }

    //Printing the reversed array
    for(int i = 0; i < len; i++)
    {
        printf("%s ", arr[i]);
    }
    printf("\n");

    //Finding the longest string in the array
    char *longest = arr[0];
    int max_len = strlen(longest);
    for(int i = 1; i < len; i++)
    {
        if(strlen(arr[i]) > max_len)
        {
            longest = arr[i];
            max_len = strlen(arr[i]);
        }
    }

    //Printing the longest string
    printf("The longest string in the array is %s with length %d\n", longest, max_len);

    //Counting the number of vowels in the longest string
    int vowel_count = 0;
    for(int i = 0; i < max_len; i++)
    {
        if(longest[i] == 'a' || longest[i] == 'e' || longest[i] == 'i' || longest[i] == 'o' || longest[i] == 'u')
        {
            vowel_count++;
        }
    }

    //Printing the number of vowels
    printf("The longest string %s has %d vowels\n", longest, vowel_count);

    return 0;
}