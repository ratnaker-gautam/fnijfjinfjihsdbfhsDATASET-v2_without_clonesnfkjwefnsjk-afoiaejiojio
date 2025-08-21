//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 5

typedef struct Candidate
{
  char name[20];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(char *candidate)
{
  int i;
  for (i = 0; i < MAX_CANDIDATES; i++)
  {
    if (strcmp(candidates[i].name, candidate) == 0)
    {
      candidates[i].votes++;
    }
  }
}

void printResults()
{
  int i;
  for (i = 0; i < MAX_CANDIDATES; i++)
  {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }
}

int main()
{
  int i;
  time_t t;
  srand(time(&t));

  // Initialize candidates
  for (i = 0; i < MAX_CANDIDATES; i++)
  {
    candidates[i].name[0] = 'a' + i;
    candidates[i].votes = 0;
  }

  // Simulate voting
  for (i = 0; i < 100; i++)
  {
    vote(candidates[rand() % MAX_CANDIDATES].name);
  }

  // Print results
  printResults();

  return 0;
}