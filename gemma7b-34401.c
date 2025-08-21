//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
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

    printf("Error: Candidate limit reached.\n");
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

    printf("Error: Invalid candidate name.\n");
}

int main()
{
    initializeCandidates();

    // Add candidates
    addCandidate("Sherlock");
    addCandidate("Watson");
    addCandidate("Lestrade");
    addCandidate("Holmes's Dog");

    // Vote
    vote("Watson");
    vote("Lestrade");
    vote("Sherlock");

    // Print results
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}