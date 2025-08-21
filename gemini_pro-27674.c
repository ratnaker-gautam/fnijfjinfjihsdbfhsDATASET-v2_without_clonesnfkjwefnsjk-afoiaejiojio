//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long long int ullint;

int main()
{
  // Declare variables
  ullint num, i, j, count = 0, mean, sum = 0, deviation, variance;
  // The default number of primes to estimate is 1 million.
  ullint numPrimes = 10000000;
  // Declare an array to store the prime numbers.
  ullint *primes = (ullint *)calloc(numPrimes, sizeof(ullint));
  if(primes == NULL)
  {
    printf("Could not allocate memory for the array of primes.\n");
    return EXIT_FAILURE;
  }

  // Calculate the mean and standard deviation of the prime numbers.
  for(num = 2; num <= (ullint)sqrt((double)numPrimes); num++)
  {
    // Check if num is prime.
    for(i = 2; i <= (ullint)sqrt((double)num); i++)
    {
      if(num % i == 0)
      {
        break;
      }
    }
    // If num is prime, add it to the array of primes.
    if(i > (ullint)sqrt((double)num))
    {
      primes[count] = num;
      count++;
    }
  }

  for(i = 0; i < count; i++)
  {
    sum += primes[i];
  }
  mean = sum / count;

  for(i = 0; i < count; i++)
  {
    deviation += pow(primes[i] - mean, 2);
  }
  variance = deviation / count;

  // Print the mean and standard deviation of the prime numbers.
  printf("The mean of the first %llu prime numbers is: %llu\n", numPrimes, mean);
  printf("The standard deviation of the first %llu prime numbers is: %llu\n", numPrimes, sqrt(variance));

  // Free the memory allocated for the array of primes.
  free(primes);

  return EXIT_SUCCESS;
}