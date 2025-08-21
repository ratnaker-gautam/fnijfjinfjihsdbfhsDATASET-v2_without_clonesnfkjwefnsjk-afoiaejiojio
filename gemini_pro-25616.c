//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
typedef struct candidate {
  char name[32];
  int votes;
} candidate_t;

// Define the data structure for a voter
typedef struct voter {
  char name[32];
  uint64_t id;
  int has_voted;
} voter_t;

// Define the data structure for the election
typedef struct election {
  candidate_t candidates[MAX_CANDIDATES];
  voter_t voters[MAX_VOTERS];
  int num_candidates;
  int num_voters;
} election_t;

// Create a new election
election_t *create_election() {
  election_t *election = malloc(sizeof(election_t));
  if (election == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for election\n");
    return NULL;
  }

  election->num_candidates = 0;
  election->num_voters = 0;

  return election;
}

// Add a candidate to the election
int add_candidate(election_t *election, char *name) {
  if (election->num_candidates >= MAX_CANDIDATES) {
    fprintf(stderr, "Error: Maximum number of candidates reached\n");
    return -1;
  }

  strcpy(election->candidates[election->num_candidates].name, name);
  election->candidates[election->num_candidates].votes = 0;

  election->num_candidates++;

  return 0;
}

// Add a voter to the election
int add_voter(election_t *election, char *name, uint64_t id) {
  if (election->num_voters >= MAX_VOTERS) {
    fprintf(stderr, "Error: Maximum number of voters reached\n");
    return -1;
  }

  strcpy(election->voters[election->num_voters].name, name);
  election->voters[election->num_voters].id = id;
  election->voters[election->num_voters].has_voted = 0;

  election->num_voters++;

  return 0;
}

// Cast a vote for a candidate
int cast_vote(election_t *election, uint64_t id, char *name) {
  // Find the voter by their ID
  int i;
  for (i = 0; i < election->num_voters; i++) {
    if (election->voters[i].id == id) {
      break;
    }
  }

  if (i == election->num_voters) {
    fprintf(stderr, "Error: Voter not found\n");
    return -1;
  }

  // Make sure the voter has not already voted
  if (election->voters[i].has_voted) {
    fprintf(stderr, "Error: Voter has already voted\n");
    return -1;
  }

  // Find the candidate by their name
  int j;
  for (j = 0; j < election->num_candidates; j++) {
    if (strcmp(election->candidates[j].name, name) == 0) {
      break;
    }
  }

  if (j == election->num_candidates) {
    fprintf(stderr, "Error: Candidate not found\n");
    return -1;
  }

  // Increment the number of votes for the candidate
  election->candidates[j].votes++;

  // Mark the voter as having voted
  election->voters[i].has_voted = 1;

  return 0;
}

// Get the winner of the election
candidate_t *get_winner(election_t *election) {
  // Find the candidate with the most votes
  int i;
  int max_votes = 0;
  candidate_t *winner = NULL;
  for (i = 0; i < election->num_candidates; i++) {
    if (election->candidates[i].votes > max_votes) {
      max_votes = election->candidates[i].votes;
      winner = &election->candidates[i];
    }
  }

  return winner;
}

// Print the results of the election
void print_results(election_t *election) {
  // Get the winner of the election
  candidate_t *winner = get_winner(election);

  // Print the name of the winner
  printf("The winner of the election is: %s\n", winner->name);

  // Print the number of votes for each candidate
  int i;
  for (i = 0; i < election->num_candidates; i++) {
    printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
  }
}

// Free the memory allocated for the election
void free_election(election_t *election) {
  free(election);
}

// Main function
int main() {
  // Create a new election
  election_t *election = create_election();
  if (election == NULL) {
    return -1;
  }

  // Add some candidates to the election
  add_candidate(election, "Alice");
  add_candidate(election, "Bob");
  add_candidate(election, "Carol");

  // Add some voters to the election
  add_voter(election, "John", 1234567890);
  add_voter(election, "Jane", 9876543210);

  // Cast some votes
  cast_vote(election, 1234567890, "Alice");
  cast_vote(election, 9876543210, "Bob");

  // Print the results of the election
  print_results(election);

  // Free the memory allocated for the election
  free_election(election);

  return 0;
}