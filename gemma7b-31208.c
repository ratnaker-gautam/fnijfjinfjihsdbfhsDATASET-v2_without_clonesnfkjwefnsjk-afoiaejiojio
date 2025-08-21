//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CANDIDATES 5
#define NUM_VOTES 100

typedef struct Candidate
{
    char name[20];
    int votes;
} Candidate;

Candidate candidates[NUM_CANDIDATES] = {
    {"John Doe", 0},
    {"Jane Doe", 0},
    {"Peter Pan", 0},
    {"Mary Poppins", 0},
    {"Captain America", 0}
};

void vote(int voter_id)
{
    printf("Please select a candidate: ");
    char candidate_name[20];
    scanf("%s", candidate_name);

    for (int i = 0; i < NUM_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidate_name) == 0)
        {
            candidates[i].votes++;
            break;
        }
    }

    printf("Your vote has been cast.\n");
}

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Generate the voter IDs
    int voter_ids[NUM_VOTES];
    for (int i = 0; i < NUM_VOTES; i++)
    {
        voter_ids[i] = rand() % NUM_VOTES;
    }

    // Simulate the voting process
    for (int i = 0; i < NUM_VOTES; i++)
    {
        vote(voter_ids[i]);
    }

    // Print the results
    for (int i = 0; i < NUM_CANDIDATES; i++)
    {
        printf("%s has received %d votes.\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}