//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CANDIDATES 3
#define NUM_VOTES 100

typedef struct Candidate
{
    char name[20];
    int votes;
} Candidate;

Candidate candidates[NUM_CANDIDATES] =
{
    {"John Doe", 0},
    {"Jane Doe", 0},
    {"Bob Doe", 0}
};

void vote(int voter_id, int candidate_id)
{
    candidates[candidate_id].votes++;
}

int main()
{
    int i, j, voter_id, candidate_id;

    // Initialize the voting system
    for (i = 0; i < NUM_CANDIDATES; i++)
    {
        candidates[i].votes = 0;
    }

    // Simulate voters
    for (i = 0; i < NUM_VOTES; i++)
    {
        voter_id = rand() % NUM_CANDIDATES;
        candidate_id = rand() % NUM_CANDIDATES;
        vote(voter_id, candidate_id);
    }

    // Print the results
    for (i = 0; i < NUM_CANDIDATES; i++)
    {
        printf("%s has received %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Find the winner
    for (i = 0; i < NUM_CANDIDATES; i++)
    {
        if (candidates[i].votes > candidates[j].votes)
        {
            printf("The winner is: %s\n", candidates[i].name);
        }
    }

    return 0;
}