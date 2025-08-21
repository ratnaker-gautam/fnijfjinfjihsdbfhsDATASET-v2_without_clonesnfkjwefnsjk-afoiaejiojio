//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: curious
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
    char voterID[20];
    int hasVoted;
} Voter;

void initializeCandidates(Candidate candidates[], int count);
void castVote(Candidate candidates[], Voter voters[], int voterCount);
void displayResults(Candidate candidates[], int count);
void clearScreen();

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int choice;
    int voterCount = 0;
    
    // Initialize the candidates
    initializeCandidates(candidates, MAX_CANDIDATES);
    
    // Main voting loop
    while(1) {
        clearScreen();
        printf("Welcome to the Electronic Voting System!\n");
        printf("1. Cast Vote\n");
        printf("2. Show Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                castVote(candidates, voters, voterCount);
                voterCount++;
                break;
            case 2:
                displayResults(candidates, MAX_CANDIDATES);
                printf("\nPress any key to continue...\n");
                getchar(); // wait for user input
                getchar(); // consume newline
                break;
            case 3:
                printf("Thank you for using the Electronic Voting System!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}

void initializeCandidates(Candidate candidates[], int count) {
    char *names[MAX_CANDIDATES] = {"Alice", "Bob", "Charlie", "Diana", "Ethan"};
    
    for(int i = 0; i < count; i++) {
        strcpy(candidates[i].name, names[i]);
        candidates[i].votes = 0; // Initialize votes to 0
    }
}

void castVote(Candidate candidates[], Voter voters[], int voterCount) {
    if (voterCount >= MAX_VOTERS) {
        printf("Maximum number of voters reached. You cannot vote anymore!\n");
        getchar(); // wait for user input to continue
        return;
    }
    
    Voter newVoter;
    int candidateChoice;
    
    printf("Enter your voter ID: ");
    scanf("%s", newVoter.voterID);
    
    // Check if voter already voted
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, newVoter.voterID) == 0) {
            printf("You have already voted!\n");
            getchar(); // wait for user input to continue
            return;
        }
    }
    
    newVoter.hasVoted = 1; // Mark as voted
    voters[voterCount] = newVoter; // Add new voter
    
    printf("Candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    
    printf("Enter the number of your chosen candidate: ");
    scanf("%d", &candidateChoice);
    
    if (candidateChoice < 1 || candidateChoice > MAX_CANDIDATES) {
        printf("Invalid candidate choice!\n");
        getchar(); // wait for user input
        return;
    }
    
    candidates[candidateChoice - 1].votes++; // Increment the vote for the selected candidate
    printf("Thank you for voting, %s!\n", candidates[candidateChoice - 1].name);
    getchar(); // wait for user input to continue
}

void displayResults(Candidate candidates[], int count) {
    printf("Voting Results:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}