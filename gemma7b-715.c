//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Voter
{
    char name[50];
    int vote;
} Voter;

void vote(Voter *v, int candidate)
{
    if (v->vote == -1)
    {
        v->vote = candidate;
    }
}

int main()
{
    Voter voters[MAX_VOTES];
    int i, v, candidate;
    char username[50];

    for (i = 0; i < MAX_VOTES; i++)
    {
        voters[i].vote = -1;
    }

    printf("Enter your username: ");
    scanf("%s", username);

    for (i = 0; i < MAX_VOTES; i++)
    {
        if (strcmp(username, voters[i].name) == 0)
        {
            printf("You have already voted.\n");
            break;
        }
    }

    if (voters[i].vote == -1)
    {
        printf("Enter the candidate you want to vote for (1-5): ");
        scanf("%d", &candidate);

        vote(voters + i, candidate);

        printf("Your vote has been cast.\n");
    }

    return 0;
}