//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    system("clear");

    // Create a list of voters
    struct voter
    {
        char name[20];
        int vote;
    } voters[100];

    // Initialize the voters
    for (int i = 0; i < 100; i++)
    {
        voters[i].name[0] = '\0';
        voters[i].vote = 0;
    }

    // Get the number of voters
    int numVoters;
    printf("Enter the number of voters: ");
    scanf("%d", &numVoters);

    // Add voters
    for (int i = 0; i < numVoters; i++)
    {
        printf("Enter the name of voter %d: ", i + 1);
        scanf("%s", voters[i].name);
    }

    // Get the list of candidates
    char candidates[10][20];

    // Initialize the candidates
    for (int i = 0; i < 10; i++)
    {
        candidates[i][0] = '\0';
    }

    // Get the number of candidates
    int numCandidates;
    printf("Enter the number of candidates: ");
    scanf("%d", &numCandidates);

    // Add candidates
    for (int i = 0; i < numCandidates; i++)
    {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf("%s", candidates[i]);
    }

    // Vote
    for (int i = 0; i < numVoters; i++)
    {
        printf("Enter the vote of voter %d: ", i + 1);
        scanf("%d", &voters[i].vote);
    }

    // Count the votes
    int voteCount[numCandidates];
    for (int i = 0; i < numCandidates; i++)
    {
        voteCount[i] = 0;
    }

    for (int i = 0; i < numVoters; i++)
    {
        voteCount[voters[i].vote - 1]++;
    }

    // Print the results
    printf("The results are:\n");
    for (int i = 0; i < numCandidates; i++)
    {
        printf("Candidate %d: %d votes\n", i + 1, voteCount[i]);
    }

    // Print the winner
    int winner = voteCount[0] - 1;
    printf("The winner is: %s\n", candidates[winner]);

    return 0;
}