//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: standalone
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
  char name[50];
  int voted;
} Voter;

// Define the structure of the election
typedef struct {
  Candidate candidates[MAX_CANDIDATES];
  Voter voters[MAX_VOTERS];
  int num_candidates;
  int num_voters;
} Election;

// Create a new election
Election* create_election() {
  Election* election = malloc(sizeof(Election));
  election->num_candidates = 0;
  election->num_voters = 0;
  return election;
}

// Add a candidate to the election
void add_candidate(Election* election, char* name) {
  strcpy(election->candidates[election->num_candidates].name, name);
  election->candidates[election->num_candidates].votes = 0;
  election->num_candidates++;
}

// Add a voter to the election
void add_voter(Election* election, char* name) {
  strcpy(election->voters[election->num_voters].name, name);
  election->voters[election->num_voters].voted = 0;
  election->num_voters++;
}

// Vote for a candidate
void vote(Election* election, char* voter_name, char* candidate_name) {
  int i, j;
  
  // Find the voter
  for (i = 0; i < election->num_voters; i++) {
    if (strcmp(election->voters[i].name, voter_name) == 0) {
      break;
    }
  }
  
  // Find the candidate
  for (j = 0; j < election->num_candidates; j++) {
    if (strcmp(election->candidates[j].name, candidate_name) == 0) {
      break;
    }
  }
  
  // Increment the candidate's vote count
  election->candidates[j].votes++;
  
  // Mark the voter as having voted
  election->voters[i].voted = 1;
}

// Print the results of the election
void print_results(Election* election) {
  int i;
  
  // Print the header
  printf("Election Results\n");
  printf("----------------\n");
  
  // Print the candidates and their vote counts
  for (i = 0; i < election->num_candidates; i++) {
    printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
  }
}

// Free the memory allocated for the election
void free_election(Election* election) {
  free(election);
}

// Main function
int main() {
  Election* election = create_election();
  
  // Add candidates to the election
  add_candidate(election, "Alice");
  add_candidate(election, "Bob");
  add_candidate(election, "Carol");
  
  // Add voters to the election
  add_voter(election, "John");
  add_voter(election, "Jane");
  add_voter(election, "Mary");
  
  // Vote for candidates
  vote(election, "John", "Alice");
  vote(election, "Jane", "Bob");
  vote(election, "Mary", "Carol");
  
  // Print the results of the election
  print_results(election);
  
  // Free the memory allocated for the election
  free_election(election);
  
  return 0;
}