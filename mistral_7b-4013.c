//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100

// Voter structure
typedef struct {
    int id;
    char name[50];
    int candidate;
} Voter;

// Initialize voters array with zeros
void init_voters(Voter voters[MAX_VOTERS]) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i + 1;
        strcpy(voters[i].name, "");
        voters[i].candidate = 0;
    }
}

// Function to add a voter to the array
void add_voter(Voter voters[MAX_VOTERS], int id, char name[50], int candidate) {
    if (is_voter_registered(voters, id)) {
        printf("Error: Voter %d is already registered.\n", id);
        return;
    }

    strcpy(voters[id - 1].name, name);
    voters[id - 1].candidate = candidate;
}

// Function to check if a voter is registered
int is_voter_registered(Voter voters[MAX_VOTERS], int id) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].id == id && strlen(voters[i].name) > 0) {
            return 1;
        }
    }

    return 0;
}

// Function to count votes
void count_votes(Voter voters[MAX_VOTERS]) {
    int votes[2] = {0};

    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].candidate > 0 && voters[i].candidate <= 2) {
            votes[voters[i].candidate - 1]++;
        }
    }

    printf("Candidate 1: %d votes\n", votes[0]);
    printf("Candidate 2: %d votes\n", votes[1]);
}

int main() {
    Voter voters[MAX_VOTERS];
    init_voters(voters);

    // Add voters
    add_voter(voters, 1, "John Doe", 1);
    add_voter(voters, 2, "Jane Smith", 2);

    // Count votes
    count_votes(voters);

    return 0;
}