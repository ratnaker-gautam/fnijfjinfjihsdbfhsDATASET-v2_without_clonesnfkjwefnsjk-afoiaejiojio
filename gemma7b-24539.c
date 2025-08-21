//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of choices
#define MAX_CHOICES 5

// Define the structure of a voter
typedef struct Voter
{
    char name[50];
    int vote;
} Voter;

// Define the structure of a choice
typedef struct Choice
{
    char name[50];
    int votes;
} Choice;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Create an array of choices
Choice choices[MAX_CHOICES];

// Function to add a voter
void addVoter(char *name)
{
    for (int i = 0; i < MAX_VOTERS; i++)
    {
        if (voters[i].name == NULL)
        {
            strcpy(voters[i].name, name);
            voters[i].vote = -1;
            return;
        }
    }

    printf("Error: The maximum number of voters has been reached.\n");
}

// Function to add a choice
void addChoice(char *name)
{
    for (int i = 0; i < MAX_CHOICES; i++)
    {
        if (choices[i].name == NULL)
        {
            strcpy(choices[i].name, name);
            choices[i].votes = 0;
            return;
        }
    }

    printf("Error: The maximum number of choices has been reached.\n");
}

// Function to vote
void vote(char *name, int choice)
{
    for (int i = 0; i < MAX_VOTERS; i++)
    {
        if (strcmp(voters[i].name, name) == 0)
        {
            voters[i].vote = choice;
            choices[choice].votes++;
            return;
        }
    }

    printf("Error: Voter not found.\n");
}

// Function to display results
void displayResults()
{
    for (int i = 0; i < MAX_CHOICES; i++)
    {
        printf("%s: %d votes\n", choices[i].name, choices[i].votes);
    }
}

int main()
{
    // Add voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bob Smith");

    // Add choices
    addChoice("Choice A");
    addChoice("Choice B");
    addChoice("Choice C");

    // Vote
    vote("John Doe", 1);
    vote("Jane Doe", 2);
    vote("Bob Smith", 1);

    // Display results
    displayResults();

    return 0;
}