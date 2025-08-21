//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

struct candidate {
  char name[50];
  int votes;
};

struct voter {
  char name[50];
  int voted;
};

// Initialize candidates and voters
struct candidate candidates[MAX_CANDIDATES];
struct voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

// Read candidates from file
void read_candidates(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  while (fscanf(fp, "%s", candidates[num_candidates].name) != EOF) {
    candidates[num_candidates].votes = 0;
    num_candidates++;
  }

  fclose(fp);
}

// Read voters from file
void read_voters(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  while (fscanf(fp, "%s", voters[num_voters].name) != EOF) {
    voters[num_voters].voted = 0;
    num_voters++;
  }

  fclose(fp);
}

// Print candidates and their votes
void print_candidates() {
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }
}

// Find candidate by name
int find_candidate(char *name) {
  for (int i = 0; i < num_candidates; i++) {
    if (strcmp(candidates[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

// Find voter by name
int find_voter(char *name) {
  for (int i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

// Vote for a candidate
void vote(char *candidate_name, char *voter_name) {
  int candidate_index = find_candidate(candidate_name);
  if (candidate_index == -1) {
    printf("Invalid candidate name\n");
    return;
  }

  int voter_index = find_voter(voter_name);
  if (voter_index == -1) {
    printf("Invalid voter name\n");
    return;
  }

  if (voters[voter_index].voted) {
    printf("Voter has already voted\n");
    return;
  }

  candidates[candidate_index].votes++;
  voters[voter_index].voted = 1;
}

// Print winner
void print_winner() {
  int max_votes = 0;
  char *winner_name = NULL;

  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      max_votes = candidates[i].votes;
      winner_name = candidates[i].name;
    }
  }

  printf("The winner is: %s\n", winner_name);
}

// Main function
int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <candidates_file> <voters_file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  read_candidates(argv[1]);
  read_voters(argv[2]);

  int choice;
  do {
    printf("\nElectronic Voting System\n");
    printf("1. Vote\n");
    printf("2. Print candidates and votes\n");
    printf("3. Print winner\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        char candidate_name[50], voter_name[50];
        printf("Enter candidate name: ");
        scanf("%s", candidate_name);
        printf("Enter voter name: ");
        scanf("%s", voter_name);
        vote(candidate_name, voter_name);
        break;
      case 2:
        print_candidates();
        break;
      case 3:
        print_winner();
        break;
      case 4:
        printf("Exiting...\n");
        break;
      default:
        printf("Invalid choice\n");
    }
  } while (choice != 4);

  return 0;
}