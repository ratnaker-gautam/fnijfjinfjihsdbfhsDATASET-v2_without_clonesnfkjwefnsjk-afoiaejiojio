//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Voter
{
    char name[50];
    int vote;
    int hasVoted;
} Voter;

Voter voters[MAX_VOTES];

void initializeVoters()
{
    for (int i = 0; i < MAX_VOTES; i++)
    {
        voters[i].hasVoted = 0;
    }
}

void castVote(char candidate)
{
    for (int i = 0; i < MAX_VOTES; i++)
    {
        if (strcmp(voters[i].name, "John Doe") == 0)
        {
            voters[i].vote = candidate;
            voters[i].hasVoted = 1;
        }
    }
}

int main()
{
    initializeVoters();

    char candidate;

    printf("Enter your name: ");
    scanf("%s", voters[0].name);

    printf("Enter your vote: ");
    scanf(" %c", &candidate);

    castVote(candidate);

    printf("Your vote has been cast. Thank you for voting!");

    return 0;
}