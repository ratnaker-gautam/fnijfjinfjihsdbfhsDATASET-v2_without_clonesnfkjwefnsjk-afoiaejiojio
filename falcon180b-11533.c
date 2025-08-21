//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Function to get the total number of candidates
int getTotalCandidates() {
    FILE *file;
    char filename[100] = "candidates.txt";
    char line[100];
    int count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        count++;
    }

    fclose(file);
    return count;
}

// Function to display the list of candidates
void displayCandidates() {
    FILE *file;
    char filename[100] = "candidates.txt";
    char line[100];
    int count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    printf("List of candidates:\n");
    while (fgets(line, sizeof(line), file)!= NULL) {
        printf("%d. %s\n", count + 1, line);
        count++;
    }

    fclose(file);
}

// Function to get the vote from the user
int getVote() {
    int vote;

    printf("Enter the number of the candidate you want to vote for:\n");
    scanf("%d", &vote);

    return vote;
}

// Function to count the votes for each candidate
void countVotes(int votes[], int totalCandidates) {
    FILE *file;
    char filename[100] = "votes.txt";
    char line[100];
    int count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    for (int i = 0; i < totalCandidates; i++) {
        votes[i] = 0;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%d", &votes[count]);
        count++;
    }

    fclose(file);
}

// Function to display the results of the election
void displayResults(int votes[], int totalCandidates) {
    printf("Election Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d. %s - %d votes\n", i + 1, "Candidate", votes[i]);
    }
}

// Main function
int main() {
    int votes[100];
    int totalCandidates = getTotalCandidates();
    int vote;

    displayCandidates();

    printf("Enter your vote:\n");
    vote = getVote();

    countVotes(votes, totalCandidates);

    displayResults(votes, totalCandidates);

    return 0;
}