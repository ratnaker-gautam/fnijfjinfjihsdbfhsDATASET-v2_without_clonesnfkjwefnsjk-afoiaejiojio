//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void addCandidate(const char* name) {
    if (candidateCount < MAX_CANDIDATES) {
        strcpy(candidates[candidateCount].name, name);
        candidates[candidateCount].votes = 0;
        candidateCount++;
    } else {
        printf("Maximum number of candidates reached!\n");
    }
}

void showCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int findVoter(const char* name) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int findCandidate(const char* name) {
    for (int i = 0; i < candidateCount; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void vote(const char* voterName, const char* candidateName) {
    int voterIndex = findVoter(voterName);
    if (voterIndex == -1) {
        if (voterCount < MAX_VOTERS) {
            strcpy(voters[voterCount].name, voterName);
            voters[voterCount].hasVoted = 0;
            voterIndex = voterCount++;
        } else {
            printf("Maximum number of voters reached!\n");
            return;
        }
    }

    if (voters[voterIndex].hasVoted) {
        printf("You have already voted!\n");
        return;
    }

    int candidateIndex = findCandidate(candidateName);
    if (candidateIndex == -1) {
        printf("Candidate not found!\n");
        return;
    }

    candidates[candidateIndex].votes++;
    voters[voterIndex].hasVoted = 1;
    printf("Vote cast for %s by %s\n", candidateName, voterName);
}

void showResults() {
    printf("Voting Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;
    char name[50];
    
    // Adding some sample candidates
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    
    while (1) {
        printf("Welcome to the Electronic Voting System!\n");
        printf("1. Show Candidates\n");
        printf("2. Vote\n");
        printf("3. Show Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character after scanf

        switch (choice) {
            case 1:
                showCandidates();
                break;
            case 2:
                printf("Enter your name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                printf("Enter candidate name to vote for: ");
                fgets(candidates[candidateCount - 1].name, sizeof(candidates[candidateCount - 1].name), stdin);
                candidates[candidateCount - 1].name[strcspn(candidates[candidateCount - 1].name, "\n")] = '\0'; // Remove newline character
                vote(name, candidates[candidateCount - 1].name);
                break;
            case 3:
                showResults();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}