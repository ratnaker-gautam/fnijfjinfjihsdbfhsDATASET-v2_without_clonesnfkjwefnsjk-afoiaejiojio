//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CANDIDATE_COUNT 3
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voterId[20];
    int hasVoted;
} Voter;

Candidate candidates[CANDIDATE_COUNT];
Voter voters[MAX_VOTERS];
int totalVoters = 0;

void initCandidates() {
    strcpy(candidates[0].name, "Alice - The Visionary");
    strcpy(candidates[1].name, "Bob - The Challenger");
    strcpy(candidates[2].name, "Charlie - The Innovator");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        candidates[i].votes = 0;
    }
}

void registerVoter() {
    if (totalVoters >= MAX_VOTERS) {
        printf("OH NO! The voter list is full! Can't register more voters!\n");
        return;
    }

    Voter newVoter;
    printf("Enter your Voter ID: ");
    scanf("%s", newVoter.voterId);
    newVoter.hasVoted = 0;

    // Shockingly adding the new voter to the list
    voters[totalVoters] = newVoter;
    totalVoters++;
    printf("WOW! You have been registered as voter with ID: %s\n", newVoter.voterId);
}

int findVoter(char *voterId) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterId, voterId) == 0) {
            return i; // Found the voter!
        }
    }
    return -1; // Voter not found! Shock and horror!
}

void castVote() {
    char voterId[20];
    printf("Enter your Voter ID to cast your vote: ");
    scanf("%s", voterId);

    int voterIndex = findVoter(voterId);
    if (voterIndex == -1) {
        printf("ALAS! Voter ID not found! You shall not pass!\n");
        return;
    }

    if (voters[voterIndex].hasVoted) {
        printf("OHH NO! You have already voted! One vote per voter, remember!\n");
        return;
    }

    printf("Select candidate to vote for:\n");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }

    int choice;
    printf("Enter your choice (1-%d): ", CANDIDATE_COUNT);
    scanf("%d", &choice);

    if (choice < 1 || choice > CANDIDATE_COUNT) {
        printf("EEP! Invalid choice! Try again!\n");
        return;
    }

    candidates[choice - 1].votes++;
    voters[voterIndex].hasVoted = 1;

    printf("HURRAY! Your vote for %s has been cast!\n", candidates[choice - 1].name);
}

void displayResults() {
    printf("\n====== Election Results ======\n");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        printf("%s received %d votes.\n", candidates[i].name, candidates[i].votes);
    }
    printf("==============================\n");
}

int main() {
    initCandidates();
    int choice;

    do {
        printf("\n********* Electronic Voting System *********\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("********************************************\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                castVote();
                break;
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting... Thank you for participating! *gasp*\n");
                break;
            default:
                printf("Whoa! That's not a valid option! Try again!\n");
                break;
        }
    } while (choice != 4);

    return 0;
}