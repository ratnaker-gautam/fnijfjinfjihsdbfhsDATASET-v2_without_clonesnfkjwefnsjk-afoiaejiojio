//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int age;
    int voter_id;
} Voter;

typedef struct {
    char name[50];
    int votes;
} Candidate;

void add_candidate(Candidate* candidates, int num_candidates, char* name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return;
        }
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(Voter* voters, int num_voters, char* name, int age, int voter_id) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return;
        }
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].age = age;
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void vote(Candidate* candidates, Voter* voters, int num_candidates, int num_voters) {
    int choice;
    for (int i = 0; i < num_voters; i++) {
        printf("Voter %d, please enter your choice (0-%d): ", voters[i].voter_id, num_candidates - 1);
        scanf("%d", &choice);
        candidates[choice].votes++;
    }
}

void print_results(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int num_candidates = 0, num_voters = 0;

    add_candidate(candidates, num_candidates, "Sherlock Holmes");
    add_candidate(candidates, num_candidates, "John Watson");
    add_candidate(candidates, num_candidates, "Mycroft Holmes");
    add_candidate(candidates, num_candidates, "Irene Adler");
    add_candidate(candidates, num_candidates, "Professor Moriarty");

    add_voter(voters, num_voters, "Sherlock Holmes", 35, 1);
    add_voter(voters, num_voters, "John Watson", 30, 2);
    add_voter(voters, num_voters, "Mycroft Holmes", 40, 3);
    add_voter(voters, num_voters, "Irene Adler", 28, 4);
    add_voter(voters, num_voters, "Professor Moriarty", 45, 5);

    vote(candidates, voters, num_candidates, num_voters);

    print_results(candidates, num_candidates);

    return 0;
}