//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 1000
#define MAX_OPTIONS 5

// Struct for storing voter information
typedef struct {
    char name[50];
    int voter_id;
    int voted;
    int choice[MAX_OPTIONS];
} Voter;

// Struct for storing election information
typedef struct {
    char name[50];
    int num_voters;
    int num_options;
    int cur_voter;
    Voter voters[MAX_VOTERS];
} Election;

// Function to initialize election
void init_election(Election *election, char *name, int num_voters, int num_options) {
    strcpy(election->name, name);
    election->num_voters = num_voters;
    election->num_options = num_options;
    election->cur_voter = 0;

    for (int i = 0; i < num_voters; i++) {
        election->voters[i].voter_id = i + 1;
        election->voters[i].voted = 0;
        for (int j = 0; j < num_options; j++) {
            election->voters[i].choice[j] = 0;
        }
    }
}

// Function to check if election is over
int is_election_over(Election *election) {
    return election->cur_voter >= election->num_voters;
}

// Function to get voter's choice
int get_voter_choice(Election *election, int voter_id) {
    return election->voters[voter_id - 1].choice[election->voters[voter_id - 1].voted];
}

// Function to increment voter's choice counter and mark as voted
void register_vote(Election *election, int voter_id, int choice) {
    election->voters[voter_id - 1].choice[election->voters[voter_id - 1].voted]++;
    election->voters[voter_id - 1].voted = (election->voters[voter_id - 1].voted + 1) % MAX_OPTIONS;
}

int main() {
    // Initialize election
    Election election;
    init_election(&election, "Example Electronic Voting System", 100, MAX_OPTIONS);

    // Simulate voters casting their votes
    srand(time(NULL));
    for (int i = 1; i <= election.num_voters; i++) {
        int voter_id = i;
        int random_choice = rand() % election.num_options;
        printf("\nVoter %d is casting their vote for option %d...", voter_id, random_choice + 1);
        register_vote(&election, voter_id, random_choice);
        printf("Vote registered successfully.\n");
    }

    // Print election results
    int sum[MAX_OPTIONS] = {0};
    printf("\n%s Election Results:\n", election.name);
    for (int i = 0; i < election.num_options; i++) {
        sum[i] = 0;
        for (int j = 1; j <= election.num_voters; j++) {
            sum[i] += get_voter_choice(&election, j);
        }
        printf("\nOption %d received %d votes.", i + 1, sum[i]);
    }

    return 0;
}