//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VOTERS 10
#define MAX_OPTIONS 3

// Struct to hold the voter data
typedef struct
{
    int id;
    char name[50];
    int age;
    int option;
} voter;

// Struct to hold the election results
typedef struct
{
    int total_voters;
    int total_options;
    char* winning_option[MAX_OPTIONS];
    int winning_voters[MAX_OPTIONS];
} election_result;

// Function to add a voter to the list
void add_voter(voter* voters, int voter_id)
{
    if(voter_id < MAX_VOTERS)
    {
        strncpy(voters[voter_id].name, "Voter", 50);
        voters[voter_id].age = 18;
        voters[voter_id].option = 0;
    }
}

// Function to cast a vote
void cast_vote(voter* voters, int voter_id)
{
    if(voter_id < MAX_VOTERS)
    {
        voters[voter_id].option = 1;
    }
}

// Function to get the total number of voters
int get_total_voters(voter* voters)
{
    int total = 0;
    for(int i = 0; i < MAX_VOTERS; i++)
    {
        if(voters[i].option == 1)
            total++;
    }
    return total;
}

// Function to get the total number of options
int get_total_options(voter* voters)
{
    int total = 0;
    for(int i = 0; i < MAX_OPTIONS; i++)
    {
        if(voters[i].option == 1)
            total++;
    }
    return total;
}

// Function to find the winning option
void find_winner(election_result* result, int total_voters, int total_options)
{
    int max_votes = 0;
    int winning_option = 0;
    int winning_voters = 0;
    
    for(int i = 0; i < total_options; i++)
    {
        if(result->winning_voters[i] > max_votes)
        {
            max_votes = result->winning_voters[i];
            winning_option = i;
            winning_voters = max_votes;
        }
    }
    
    result->winning_option[0] = winning_option;
    result->winning_voters[0] = winning_voters;
}

// Function to display the results
void display_results(election_result* result)
{
    printf("Total number of voters: %d\n", result->total_voters);
    printf("Total number of options: %d\n", result->total_options);
    printf("Winning Option: %s\n", result->winning_option[0]);
    printf("Winning Voters: %d\n", result->winning_voters[0]);
}

// Function to run the election
int main()
{
    voter voters[MAX_VOTERS];
    election_result result;
    
    result.total_voters = 0;
    result.total_options = 0;
    
    result.winning_option[0] = "Option1";
    result.winning_voters[0] = 0;
    
    // Add voters
    add_voter(voters, 1);
    add_voter(voters, 2);
    add_voter(voters, 3);
    add_voter(voters, 4);
    add_voter(voters, 5);
    add_voter(voters, 6);
    add_voter(voters, 7);
    add_voter(voters, 8);
    add_voter(voters, 9);
    add_voter(voters, 10);
    
    // Cast votes
    cast_vote(voters, 1);
    cast_vote(voters, 3);
    cast_vote(voters, 4);
    cast_vote(voters, 6);
    cast_vote(voters, 7);
    cast_vote(voters, 8);
    cast_vote(voters, 9);
    cast_vote(voters, 10);
    cast_vote(voters, 2);
    cast_vote(voters, 5);
    
    // Find the winner
    find_winner(&result, get_total_voters(voters), get_total_options(voters));
    
    // Display the results
    display_results(&result);
    
    return 0;
}