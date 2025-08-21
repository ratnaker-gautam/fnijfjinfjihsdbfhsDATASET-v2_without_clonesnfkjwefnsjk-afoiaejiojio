//Gemma-7B DATASET v1.0 Category: Table Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of 10 numbers
    int numbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Shuffle the array
    shuffle(numbers, 10);

    // Print the shuffled array
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    // Calculate the mean of the shuffled array
    int mean = calculate_mean(numbers, 10);

    // Print the mean
    printf("The mean of the shuffled array is: %d", mean);

    return 0;
}

void shuffle(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        int r = rand() % n;
        int temp = arr[i];
        arr[i] = arr[r];
        arr[r] = temp;
    }
}

int calculate_mean(int *arr, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
    return sum / n;
}