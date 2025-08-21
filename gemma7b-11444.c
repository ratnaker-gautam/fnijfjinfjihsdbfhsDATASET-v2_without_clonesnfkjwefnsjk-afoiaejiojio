//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Candidate
{
    char name[20];
    int votes;
} Candidate;

void initializeCandidates(Candidate *candidates)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }
}

void addVote(Candidate *candidates, char voter_choice)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, voter_choice) == 0)
        {
            candidates[i].votes++;
            break;
        }
    }
}

int main()
{
    Candidate candidates[MAX_CANDIDATES];
    initializeCandidates(candidates);

    // Mock voter registration and voting
    addVote(candidates, "John Doe");
    addVote(candidates, "Jane Doe");
    addVote(candidates, "Peter Pan");

    // Print candidate results
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s has received %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}