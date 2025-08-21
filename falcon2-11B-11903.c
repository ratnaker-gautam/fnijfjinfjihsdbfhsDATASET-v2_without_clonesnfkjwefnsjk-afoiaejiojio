//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Structure to represent a voter
typedef struct {
    char name[50];
    int candidate_id;
} Voter;

// Function to count votes for a candidate
void countVotes(Candidate* candidates, int num_candidates, Voter* voters, int num_voters) {
    int total_votes = 0;

    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }

    for (int i = 0; i < num_voters; i++) {
        int index = -1;

        for (int j = 0; j < num_candidates; j++) {
            if (candidates[j].name == voters[i].name) {
                index = j;
                break;
            }
        }

        if (index!= -1) {
            candidates[index].votes++;
        }
    }

    for (int i = 0; i < num_candidates; i++) {
        printf("Candidate %s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to add a candidate to the list
void addCandidate(Candidate* candidates, int* num_candidates, char* name) {
    Candidate candidate;
    strcpy(candidate.name, name);
    candidate.votes = 0;
    candidates[*num_candidates] = candidate;
    (*num_candidates)++;
}

// Function to add a voter to the list
void addVoter(Voter* voters, int* num_voters, char* name, int candidate_id) {
    Voter voter;
    strcpy(voter.name, name);
    voter.candidate_id = candidate_id;
    voters[*num_voters] = voter;
    (*num_voters)++;
}

// Function to print the list of candidates and voters
void printList(Candidate* candidates, int num_candidates, Voter* voters, int num_voters) {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("  %s: %d\n", candidates[i].name, candidates[i].votes);
    }

    printf("\nVoters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("  %s: %d\n", voters[i].name, voters[i].candidate_id);
    }
}

int main() {
    Candidate candidates[10];
    int num_candidates = 0;

    Voter voters[10];
    int num_voters = 0;

    addCandidate(candidates, &num_candidates, "Candidate A");
    addCandidate(candidates, &num_candidates, "Candidate B");
    addCandidate(candidates, &num_candidates, "Candidate C");

    addVoter(voters, &num_voters, "Voter 1", 0);
    addVoter(voters, &num_voters, "Voter 2", 1);
    addVoter(voters, &num_voters, "Voter 3", 2);
    addVoter(voters, &num_voters, "Voter 4", 0);

    countVotes(candidates, num_candidates, voters, num_voters);

    printList(candidates, num_candidates, voters, num_voters);

    return 0;
}