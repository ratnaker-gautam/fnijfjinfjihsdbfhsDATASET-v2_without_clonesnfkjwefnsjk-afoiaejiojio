//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: real-life
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

//function for generating random numbers between 1 and 100
int randnum(int min, int max)
{
    return rand()%(max-min+1)+min;
}

//function for calculating the average of an array of numbers
double avg(int arr[], int n)
{
    int sum = 0;
    for(int i=0; i<n; i++)
        sum += arr[i];
    return (double)sum/n;
}

int main()
{
    srand(time(NULL)); //initialize random seed with current time

    int n = randnum(1, 20); //generate random number of elements for the array
    int arr[n]; //declare array with random number of elements

    //fill array with random numbers between 1 and 100
    for(int i=0; i<n; i++)
        arr[i] = randnum(1, 100);

    //print the array
    printf("Array: ");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    //calculate the average of the array
    double avg_arr = avg(arr, n);
    printf("Average: %.2f\n", avg_arr);

    //calculate the standard deviation of the array
    double avg_sq = avg(arr, n);
    double sum_sq = 0;
    for(int i=0; i<n; i++)
        sum_sq += pow(arr[i]-avg_arr, 2);
    double std_dev = sqrt(sum_sq/n);
    printf("Standard Deviation: %.2f\n", std_dev);

    //sort the array in ascending order
    for(int i=0; i<n-1; i++)
        for(int j=i+1; j<n; j++)
        {
            if(arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

    //print the sorted array
    printf("Sorted Array: ");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}