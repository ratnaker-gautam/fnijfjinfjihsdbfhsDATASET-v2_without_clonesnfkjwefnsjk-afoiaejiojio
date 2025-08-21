//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5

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

void addVote(char candidateName)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidateName) == 0)
        {
            candidates[i].votes++;
            break;
        }
    }
}

void displayResults()
{
    printf("Election Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    int winnerIndex = 0;
    for (int i = 1; i < MAX_CANDIDATES; i++)
    {
        if (candidates[winnerIndex].votes < candidates[i].votes)
        {
            winnerIndex = i;
        }
    }

    printf("Winner: %s\n", candidates[winnerIndex].name);
}

int main()
{
    initializeCandidates();

    // Add votes
    addVote("John Doe");
    addVote("Jane Doe");
    addVote("Peter Pan");

    // Display results
    displayResults();

    return 0;
}