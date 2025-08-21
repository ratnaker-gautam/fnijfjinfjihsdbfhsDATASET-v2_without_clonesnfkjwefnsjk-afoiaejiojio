//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 100

typedef struct Voter
{
    char name[50];
    int vote_id;
    int vote_cast;
} Voter;

typedef struct Candidate
{
    char name[50];
    int vote_count;
} Candidate;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTES];

void initialize()
{
    int i;

    for (i = 0; i < MAX_CANDIDATES; i++)
    {
        candidates[i].name[0] = '\0';
        candidates[i].vote_count = 0;
    }

    for (i = 0; i < MAX_VOTES; i++)
    {
        voters[i].name[0] = '\0';
        voters[i].vote_id = -1;
        voters[i].vote_cast = 0;
    }
}

void cast_vote(int voter_id, int candidate_id)
{
    int i;

    for (i = 0; i < MAX_VOTES; i++)
    {
        if (voters[i].vote_id == voter_id)
        {
            if (voters[i].vote_cast == 0)
            {
                voters[i].vote_cast = 1;
                candidates[candidate_id].vote_count++;
                break;
            }
            else
            {
                printf("Error: You have already voted.\n");
            }
        }
    }

    if (i == MAX_VOTES)
    {
        printf("Error: Invalid voter ID.\n");
    }
}

void display_results()
{
    int i;

    printf("Results:\n");

    for (i = 0; i < MAX_CANDIDATES; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].vote_count);
    }

    printf("Total Votes: %d\n", MAX_VOTES);
}

int main()
{
    initialize();

    cast_vote(1, 2);
    cast_vote(2, 3);
    cast_vote(3, 1);
    cast_vote(4, 2);

    display_results();

    return 0;
}