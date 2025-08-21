//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a voter
typedef struct Voter
{
    char name[20];
    int vote;
} Voter;

// Create an array of voters
Voter voters[100];

// Function to add a voter to the array
void addVoter(char *name, int vote)
{
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        if (voters[i].name == NULL)
        {
            strcpy(voters[i].name, name);
            voters[i].vote = vote;
            return;
        }
    }

    // If no empty slots, expand the array
    printf("Error: Voter list is full.\n");
}

// Function to vote
void vote(char *name, int vote)
{
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        if (strcmp(voters[i].name, name) == 0)
        {
            voters[i].vote = vote;
            return;
        }
    }

    // If voter not found, print error
    printf("Error: Voter not found.\n");
}

// Main function
int main()
{
    // Add voters
    addVoter("Romeo", 1);
    addVoter("Juliet", 2);
    addVoter("Benvolio", 1);
    addVoter("Tybalt", 2);

    // Vote
    vote("Romeo", 2);
    vote("Juliet", 1);

    // Print results
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        if (voters[i].name != NULL)
        {
            printf("%s: Vote: %d\n", voters[i].name, voters[i].vote);
        }
    }

    return 0;
}