//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTES 100

typedef struct Voter
{
    char name[50];
    int vote_count;
} Voter;

Voter voters[MAX_VOTES];

void vote(char voter_name, int vote_choice)
{
    int i = 0;
    for (i = 0; i < MAX_VOTES; i++)
    {
        if (strcmp(voters[i].name, voter_name) == 0)
        {
            voters[i].vote_count++;
            break;
        }
    }
}

int main()
{
    int i = 0;
    for (i = 0; i < MAX_VOTES; i++)
    {
        strcpy(voters[i].name, "");
        voters[i].vote_count = 0;
    }

    time_t t = time(NULL);
    srand(t);

    // Simulate voters
    for (i = 0; i < 10; i++)
    {
        strcpy(voters[i].name, "Voter " + i);
        voters[i].vote_count = rand() % MAX_VOTES;
    }

    // Simulate voting
    for (i = 0; i < 10; i++)
    {
        vote(voters[i].name, rand() % 2);
    }

    // Print results
    for (i = 0; i < MAX_VOTES; i++)
    {
        printf("%s has voted %d times\n", voters[i].name, voters[i].vote_count);
    }

    return 0;
}