//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_CANDIDATES 5

typedef struct Candidate
{
    char name[50];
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

void addCandidate(char *name)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (candidates[i].name[0] == '\0')
        {
            strcpy(candidates[i].name, name);
            return;
        }
    }

    printf("Error: maximum number of candidates reached.\n");
}

void vote(char *candidate)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidate) == 0)
        {
            candidates[i].votes++;
            return;
        }
    }

    printf("Error: candidate not found.\n");
}

void displayResults()
{
    printf("Election Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    printf("Winner: %s\n", candidates[0].name);
}

int main()
{
    initializeCandidates();

    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addCandidate("Bill Smith");

    // Vote
    vote("John Doe");
    vote("Jane Doe");
    vote("Bill Smith");

    // Display results
    displayResults();

    return 0;
}