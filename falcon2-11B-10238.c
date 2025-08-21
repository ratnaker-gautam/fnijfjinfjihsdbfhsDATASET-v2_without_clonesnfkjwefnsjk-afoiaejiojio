//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

// global variable to hold the votes
int votes[100];
int total_votes = 0;

// global variable to hold the candidate names
char candidates[100][100];

// function to initialize the system
void initSystem() {
    // reset the votes
    for (int i = 0; i < 100; i++) {
        votes[i] = 0;
    }
    total_votes = 0;

    // clear the candidate names
    for (int i = 0; i < 100; i++) {
        strcpy(candidates[i], "");
    }
}

// function to add a candidate to the system
void addCandidate(const char* name) {
    // check if the candidate name already exists
    for (int i = 0; i < 100; i++) {
        if (strcmp(candidates[i], name) == 0) {
            printf("Candidate '%s' already exists.\n", name);
            return;
        }
    }

    // add the candidate name to the list
    strcpy(candidates[total_votes], name);
    total_votes++;
}

// function to start the voting process
void startVoting() {
    int choice = 0;
    printf("Welcome to the electronic voting system!\n");
    printf("Please enter your candidate choice:\n");
    for (int i = 0; i < total_votes; i++) {
        printf("%d) %s\n", i+1, candidates[i]);
    }
    printf("Enter 0 to exit.\n");

    while (1) {
        printf("Choice: ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        votes[choice-1]++;
    }

    printf("Thank you for voting!\n");
}

// function to count the votes
void countVotes() {
    for (int i = 0; i < total_votes; i++) {
        printf("%s - %d votes\n", candidates[i], votes[i]);
    }
}

// function to handle SIGINT
void handleSIGINT(int sig) {
    printf("\nTerminating the program...\n");
    exit(0);
}

// main function
int main() {
    initSystem();
    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");
    startVoting();
    countVotes();
    return 0;
}