//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    char name[50];
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

void addCandidate(char* name) {
    int i = 0;
    while (i < MAX_CANDIDATES && candidates[i].name[0]!= '\0') {
        i++;
    }
    strcpy(candidates[i].name, name);
    candidates[i].votes = 0;
}

void addVoter(char* name) {
    int i = 0;
    while (i < MAX_VOTERS && voters[i].name[0]!= '\0') {
        i++;
    }
    strcpy(voters[i].name, name);
    voters[i].voted = 0;
}

void vote(char* voterName, int candidateIndex) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, voterName) == 0 &&!voters[i].voted) {
            candidates[candidateIndex].votes++;
            voters[i].voted = 1;
            break;
        }
    }
}

void displayResults() {
    int maxVotes = 0;
    int winnerIndex = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winnerIndex = i;
        }
    }
    printf("Election Results:\n");
    printf("-----------------\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
    printf("\nWinner: %s with %d votes\n", candidates[winnerIndex].name, maxVotes);
}

int main() {
    srand(time(NULL));
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addVoter("Alice");
    addVoter("Bob");
    addVoter("Charlie");
    vote("Alice", 0);
    vote("Bob", 1);
    vote("Charlie", 0);
    displayResults();
    return 0;
}