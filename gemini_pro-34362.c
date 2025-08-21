//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct
{
    char name[50];
    int votes;
} candidate;

typedef struct
{
    int id;
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates;
int num_voters;
int num_votes_cast;

void initialize_candidates()
{
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++)
    {
        candidates[i].votes = 0;
    }
}

void initialize_voters()
{
    int i;
    for (i = 0; i < MAX_VOTERS; i++)
    {
        voters[i].voted = 0;
    }
}

int get_candidate_index(char *name)
{
    int i;
    for (i = 0; i < num_candidates; i++)
    {
        if (strcmp(candidates[i].name, name) == 0)
        {
            return i;
        }
    }
    return -1;
}

int get_voter_index(int id)
{
    int i;
    for (i = 0; i < num_voters; i++)
    {
        if (voters[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

void cast_vote(int voter_index, int candidate_index)
{
    if (voter_index == -1)
    {
        printf("Invalid voter ID\n");
        return;
    }
    if (candidate_index == -1)
    {
        printf("Invalid candidate name\n");
        return;
    }
    if (voters[voter_index].voted)
    {
        printf("Voter has already voted\n");
        return;
    }
    candidates[candidate_index].votes++;
    voters[voter_index].voted = 1;
    num_votes_cast++;
}

void print_results()
{
    int i;
    printf("Election results:\n");
    for (i = 0; i < num_candidates; i++)
    {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("Total votes cast: %d\n", num_votes_cast);
}

int main()
{
    int i;
    char input[50];
    num_candidates = 0;
    num_voters = 0;
    num_votes_cast = 0;
    initialize_candidates();
    initialize_voters();
    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);
    for (i = 0; i < num_candidates; i++)
    {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf("%s", candidates[i].name);
    }
    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);
    for (i = 0; i < num_voters; i++)
    {
        printf("Enter the ID of voter %d: ", i + 1);
        scanf("%d", &voters[i].id);
    }
    while (1)
    {
        printf("Enter 'vote' to cast a vote, 'results' to view the results, or 'exit' to quit: ");
        scanf("%s", input);
        if (strcmp(input, "vote") == 0)
        {
            int voter_id, candidate_index;
            printf("Enter your voter ID: ");
            scanf("%d", &voter_id);
            printf("Enter the name of the candidate you wish to vote for: ");
            scanf("%s", input);
            candidate_index = get_candidate_index(input);
            cast_vote(get_voter_index(voter_id), candidate_index);
        }
        else if (strcmp(input, "results") == 0)
        {
            print_results();
        }
        else if (strcmp(input, "exit") == 0)
        {
            break;
        }
        else
        {
            printf("Invalid input\n");
        }
    }
    return 0;
}