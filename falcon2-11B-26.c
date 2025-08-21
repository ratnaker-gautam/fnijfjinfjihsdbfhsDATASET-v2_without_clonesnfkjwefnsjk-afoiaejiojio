//Falcon2-11B DATASET v1.0 Category: Prime Number Generator ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>

int main()
{
    // Variables declaration
    int low, high, i, j, k, m, n;
    int *arr;
    int *primes;
    
    // Input the lower and upper limit of the range
    printf("Enter the lower limit of the range: ");
    scanf("%d", &low);
    printf("Enter the upper limit of the range: ");
    scanf("%d", &high);
    
    // Check if the range is valid
    if (low > high)
    {
        printf("Invalid range. The lower limit cannot be greater than the upper limit.\n");
        return 1;
    }
    
    // Allocate memory for an array of size (high - low + 1)
    arr = (int *)malloc(sizeof(int) * (high - low + 1));
    
    // Fill the array with numbers from low to high
    for (i = low; i <= high; i++)
    {
        arr[i - low] = i;
    }
    
    // Initialize an array of size (high - low + 1) to store the prime numbers
    primes = (int *)malloc(sizeof(int) * (high - low + 1));
    
    // Function to check if a number is prime
    int isPrime(int n)
    {
        if (n <= 1)
        {
            return 0;
        }
        
        for (i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
            {
                return 0;
            }
        }
        
        return 1;
    }
    
    // Iterate through the array and check if each number is prime
    for (i = 0; i < high - low + 1; i++)
    {
        if (isPrime(arr[i]))
        {
            primes[i] = arr[i];
        }
    }
    
    // Print the prime numbers
    printf("The prime numbers within the range [%d, %d] are: ", low, high);
    for (i = 0; i < high - low + 1; i++)
    {
        printf("%d ", primes[i]);
    }
    
    // Free the allocated memory
    free(arr);
    free(primes);
    
    return 0;
}