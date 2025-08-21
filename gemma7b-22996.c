//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTES 10

typedef struct Voter
{
    char name[20];
    int vote;
} Voter;

Voter voters[MAX_VOTES];

void verify_voter(char *name)
{
    int i = 0;
    for (i = 0; i < MAX_VOTES; i++)
    {
        if (strcmp(name, voters[i].name) == 0)
        {
            return;
        }
    }

    printf("Error: voter not found.\n");
    exit(1);
}

void cast_vote(int vote)
{
    int i = 0;
    for (i = 0; i < MAX_VOTES; i++)
    {
        if (strcmp(voters[i].name, "John Doe") == 0)
        {
            voters[i].vote = vote;
            return;
        }
    }

    printf("Error: voter not found.\n");
    exit(1);
}

int main()
{
    verify_voter("John Doe");
    cast_vote(5);

    return 0;
}