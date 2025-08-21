//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_VOTERS 100
#define MAX_OPTIONS 3

typedef struct {
    int voter_id;
    int option[MAX_OPTIONS];
} Voter;

void init_voters(Voter voters[MAX_VOTERS]);
void print_menu();
void record_vote(Voter* voter, int option);
int vote_count(Voter voters[MAX_VOTERS], int option);

int main() {
    srand(time(NULL));
    Voter voters[MAX_VOTERS];
    int i, option;

    init_voters(voters);

    printf("\n** Welcome to the Joke-lectronic Voting System! **\n");
    printf("Here are your funny options:\n");

    print_menu();

    for (i = 0; i < MAX_VOTERS; i++) {
        printf("\nVoter %d, please cast your funny vote:\n", i + 1);
        scanf("%d", &option);
        record_vote(&voters[i], option);
    }

    printf("\n** The results are in! **\n");
    for (option = 0; option < MAX_OPTIONS; option++) {
        printf("\nOption %d received %d votes.", option + 1, vote_count(voters, option));
    }

    return 0;
}

void init_voters(Voter voters[MAX_VOTERS]) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = i + 1;
        for (int j = 0; j < MAX_OPTIONS; j++) {
            voters[i].option[j] = -1;
        }
    }
}

void print_menu() {
    printf("\n1. The Laughing Stock\n2. The Comedy Quack\n3. The Joke's on You\n");
}

void record_vote(Voter* voter, int option) {
    voter->option[option] = 1;
}

int vote_count(Voter voters[MAX_VOTERS], int option) {
    int count = 0;

    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].option[option] == 1) {
            count++;
        }
    }

    return count;
}