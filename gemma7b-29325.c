//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10

typedef struct Candidate
{
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(char candidate)
{
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        if (strcmp(candidates[i].name, candidate) == 0)
        {
            candidates[i].votes++;
            break;
        }
    }
}

int main()
{
    // Initialize candidates
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        candidates[i].votes = 0;
        candidates[i].name[0] = '\0';
    }

    // Get candidate names
    printf("Enter candidate names (separated by commas): ");
    char* names = NULL;
    getline(&names, NULL, stdin);

    // Split candidate names into votes
    char* token = strtok(names, ",");
    while (token)
    {
        vote(token);
        token = strtok(NULL, ",");
    }

    // Print results
    printf("Results:");
    for (int i = 0; i < MAX_CANDIDATES; i++)
    {
        printf(" %s: %d votes", candidates[i].name, candidates[i].votes);
    }

    return 0;
}