//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }
}

void addVote(char candidateName)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidateName) == 0)
        {
            candidates[i].votes++;
            return;
        }
    }

    // Candidate not found, error
    printf("Error: Invalid candidate name.\n");
}

int main()
{
    initializeCandidates();

    // Voting process
    addVote("John Doe");
    addVote("Jane Doe");
    addVote("Bill Smith");
    addVote("Mary Johnson");

    // Print results
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}