//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
  char name[50];
  int votes;
} Candidate;

// Define the structure of a voter
typedef struct {
  int id;
  int hasVoted;
} Voter;

// Define the array of candidates
Candidate candidates[MAX_CANDIDATES];

// Define the array of voters
Voter voters[MAX_VOTERS];

// Initialize the voting system
void initVotingSystem() {
  // Initialize the candidates
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].name[0] = '\0';
    candidates[i].votes = 0;
  }

  // Initialize the voters
  for (int i = 0; i < MAX_VOTERS; i++) {
    voters[i].id = i + 1;
    voters[i].hasVoted = 0;
  }
}

// Print the list of candidates
void printCandidates() {
  printf("Candidates:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name[0] != '\0') {
      printf("%d. %s\n", i + 1, candidates[i].name);
    }
  }
}

// Add a candidate to the voting system
void addCandidate(char *name) {
  // Find the first empty slot in the array of candidates
  int i;
  for (i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name[0] == '\0') {
      break;
    }
  }

  // If there is no empty slot, print an error message
  if (i == MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached.\n");
    return;
  }

  // Add the candidate to the array of candidates
  strcpy(candidates[i].name, name);
}

// Cast a vote for a candidate
void castVote(int voterId, int candidateId) {
  // Check if the voter has already voted
  if (voters[voterId - 1].hasVoted) {
    printf("Error: Voter has already voted.\n");
    return;
  }

  // Check if the candidate is valid
  if (candidateId < 1 || candidateId > MAX_CANDIDATES || candidates[candidateId - 1].name[0] == '\0') {
    printf("Error: Invalid candidate.\n");
    return;
  }

  // Cast the vote
  candidates[candidateId - 1].votes++;
  voters[voterId - 1].hasVoted = 1;
}

// Print the results of the election
void printResults() {
  // Find the candidate with the most votes
  int maxVotes = 0;
  int winnerId = -1;
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > maxVotes) {
      maxVotes = candidates[i].votes;
      winnerId = i;
    }
  }

  // Print the winner
  if (winnerId == -1) {
    printf("No winner: There was a tie.\n");
  } else {
    printf("Winner: %s (%d votes)\n", candidates[winnerId].name, maxVotes);
  }
}

// Main function
int main() {
  // Initialize the voting system
  initVotingSystem();

  // Add candidates to the voting system
  addCandidate("Alice");
  addCandidate("Bob");
  addCandidate("Charlie");

  // Print the list of candidates
  printCandidates();

  // Cast votes
  castVote(1, 1);
  castVote(2, 2);
  castVote(3, 3);
  castVote(4, 1);
  castVote(5, 2);

  // Print the results of the election
  printResults();

  return 0;
}