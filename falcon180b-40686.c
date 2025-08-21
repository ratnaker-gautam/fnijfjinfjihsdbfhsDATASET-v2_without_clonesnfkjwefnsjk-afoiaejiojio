//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 10

typedef struct {
    char name[30];
    int votes;
} candidate_t;

typedef struct {
    char name[30];
    int age;
    int votes[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void add_candidate(char* name) {
    int i;
    for(i = 0; i < MAX_CANDIDATES; i++) {
        if(candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void add_voter(char* name, int age) {
    int i;
    for(i = 0; i < MAX_VOTERS; i++) {
        if(voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].age = age;
            break;
        }
    }
}

void vote(int voter_id, int candidate_id) {
    int i;
    for(i = 0; i < MAX_VOTERS; i++) {
        if(voters[i].name[0]!= '\0' && voters[i].age == 18) {
            if(voters[i].votes[candidate_id] == 0) {
                voters[i].votes[candidate_id] = 1;
                candidates[candidate_id].votes++;
            }
        }
    }
}

void print_candidates() {
    int i;
    for(i = 0; i < MAX_CANDIDATES; i++) {
        if(candidates[i].name[0]!= '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

void print_voters() {
    int i;
    for(i = 0; i < MAX_VOTERS; i++) {
        if(voters[i].name[0]!= '\0') {
            printf("%s (%d) voted for:\n", voters[i].name, voters[i].age);
            int j;
            for(j = 0; j < MAX_CANDIDATES; j++) {
                if(voters[i].votes[j] == 1) {
                    printf("%s\n", candidates[j].name);
                }
            }
        }
    }
}

int main() {
    int i;
    for(i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }
    for(i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].age = 0;
        memset(voters[i].votes, 0, sizeof(voters[i].votes));
    }
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");
    add_voter("Alice", 18);
    add_voter("Bob", 19);
    add_voter("Charlie", 21);
    vote(0, 0);
    vote(1, 0);
    vote(2, 1);
    print_candidates();
    print_voters();
    return 0;
}