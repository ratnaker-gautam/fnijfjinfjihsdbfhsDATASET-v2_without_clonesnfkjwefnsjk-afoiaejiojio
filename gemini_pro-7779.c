//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to find the Romeo in an array of Juliets
int findRomeo(char *arr[], int n, char *Romeo)
{
  for (int i = 0; i < n; i++)
  {
    if (strcmp(arr[i], Romeo) == 0)
    {
      return i;
    }
  }
  return -1;
}

// Function to print the array of Juliets
void printJuliets(char *arr[], int n)
{
  for (int i = 0; i < n; i++)
  {
    printf("%s\n", arr[i]);
  }
}

int main()
{
  // Initialize the array of Juliets
  char *Juliets[] = {"Rosaline", "Tybalt", "Mercutio", "Benvolio", "Paris", "Friar Laurence", "Nurse"};
  int n = sizeof(Juliets) / sizeof(Juliets[0]);

  // Print the array of Juliets
  printf("The Juliets are:\n");
  printJuliets(Juliets, n);

  // Find Romeo in the array of Juliets
  int RomeoIndex = findRomeo(Juliets, n, "Romeo");

  // Print the result
  if (RomeoIndex == -1)
  {
    printf("Romeo is not in the array.\n");
  }
  else
  {
    printf("Romeo is at index %d in the array.\n", RomeoIndex);
  }

  return 0;
}