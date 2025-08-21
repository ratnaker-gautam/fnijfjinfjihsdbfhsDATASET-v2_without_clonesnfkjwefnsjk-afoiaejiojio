//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    int votes;
} Candidate;

typedef struct {
    int id;
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES] = {{"Alice", 0}, {"Bob", 0}, {"Chris", 0}, {"Diana", 0}, {"Eve", 0}};
Voter voters[MAX_VOTERS];
int totalVotes = 0;

void initializeVoters() {
    for(int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i + 1;
        voters[i].hasVoted = 0;
    }
}

void displayCandidates() {
    printf("\n=== Candidates ===\n");
    for(int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    printf("===================\n");
}

void castVote(int voterId) {
    if(voters[voterId - 1].hasVoted) {
        printf("Voter %d has already voted! You can't vote again!\n", voterId);
        return;
    }

    int choice;
    printf("Enter the candidate number (1-%d): ", MAX_CANDIDATES);
    scanf("%d", &choice);

    if(choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice! Please vote again.\n");
        return;
    }

    candidates[choice - 1].votes++;
    voters[voterId - 1].hasVoted = 1;
    totalVotes++;
    printf("Thank you! Voter %d has successfully voted for %s.\n", voterId, candidates[choice - 1].name);
}

void displayResults() {
    printf("\n=== Election Results ===\n");
    for(int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes (%.2f%%)\n", candidates[i].name, candidates[i].votes,
               (totalVotes == 0 ? 0.0 : (candidates[i].votes * 100.0 / totalVotes)));
    }
    printf("========================\n");
}

int main() {
    initializeVoters();
    
    int numVoters;
    printf("Enter the number of voters (max %d): ", MAX_VOTERS);
    scanf("%d", &numVoters);

    if(numVoters < 1 || numVoters > MAX_VOTERS) {
        printf("Invalid number of voters! Exiting...\n");
        return 1;
    }

    for(int i = 0; i < numVoters; i++) {
        displayCandidates();
        castVote(i + 1);
    }

    displayResults();
    
    return 0;
}