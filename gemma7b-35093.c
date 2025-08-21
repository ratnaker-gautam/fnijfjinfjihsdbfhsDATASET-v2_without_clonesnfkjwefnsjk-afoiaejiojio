//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Candidate
{
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void initializeCandidates()
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        candidates[i].votes = 0;
    }
}

void castVote(char candidate)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidate) == 0)
        {
            candidates[i].votes++;
            break;
        }
    }
}

int main()
{
    initializeCandidates();

    // Simulate voting
    castVote("John Doe");
    castVote("Jane Doe");
    castVote("Peter Pan");

    // Print results
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s has received %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}