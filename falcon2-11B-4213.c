//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    srand(time(0)); // Set the seed for random number generation

    // Create a structure to store candidate information
    typedef struct {
        char name[50];
        int votes;
    } Candidate;

    // Initialize an array of candidate structures
    Candidate candidates[3] = {{"Candidate 1", 0}, {"Candidate 2", 0}, {"Candidate 3", 0}};

    // Function to display the list of candidates
    void displayCandidates() {
        printf("List of Candidates:\n");
        for (int i = 0; i < 3; i++) {
            printf("Name: %s\n", candidates[i].name);
            printf("Votes: %d\n", candidates[i].votes);
        }
    }

    // Function to allow a voter to cast their vote
    void castVote(int index) {
        if (index >= 0 && index < 3) {
            candidates[index].votes++;
        } else {
            printf("Invalid candidate index. Please choose a valid candidate.\n");
        }
    }

    // Function to tally the votes and determine the winner
    void tallyVotes() {
        int maxVotes = 0;
        int winnerIndex = 0;

        for (int i = 0; i < 3; i++) {
            if (candidates[i].votes > maxVotes) {
                maxVotes = candidates[i].votes;
                winnerIndex = i;
            }
        }

        printf("Winner: %s\n", candidates[winnerIndex].name);
    }

    int numVoters = 10; // Number of voters to simulate
    int votes[numVoters]; // Array to store the votes for each voter

    // Simulate voter votes
    for (int i = 0; i < numVoters; i++) {
        int index = rand() % 3; // Randomly select a candidate index
        votes[i] = index; // Store the index of the selected candidate in the votes array
    }

    // Display the list of candidates before voting
    displayCandidates();

    // Simulate voter voting
    for (int i = 0; i < numVoters; i++) {
        int index = votes[i]; // Retrieve the index of the selected candidate from the votes array
        castVote(index); // Cast the vote for the selected candidate
    }

    // Display the list of candidates after voting
    displayCandidates();

    // Tally the votes and determine the winner
    tallyVotes();

    return 0;
}