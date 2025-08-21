//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
  int id;
  char name[20];
  int votes;
} Candidate;

typedef struct {
  int id;
  char name[20];
  char password[20];
  int votes;
} Voter;

void print_menu() {
  printf("1. Add candidate\n");
  printf("2. Add voter\n");
  printf("3. Vote\n");
  printf("4. Show results\n");
  printf("5. Exit\n");
}

int main() {
  Candidate candidates[MAX_CANDIDATES];
  Voter voters[MAX_VOTERS];
  int num_candidates = 0;
  int num_voters = 0;
  int voter_id = 0;
  int candidate_id = 0;

  while (1) {
    print_menu();
    int choice = get_int("Enter your choice: ");
    switch (choice) {
      case 1:
        add_candidate(candidates, &num_candidates);
        break;
      case 2:
        add_voter(voters, &num_voters);
        break;
      case 3:
        vote(voters, candidates, num_candidates, num_voters);
        break;
      case 4:
        show_results(candidates, num_candidates);
        break;
      case 5:
        return 0;
    }
  }

  return 0;
}

void add_candidate(Candidate *candidates, int *num_candidates) {
  char name[20];
  printf("Enter the name of the candidate: ");
  scanf("%s", name);

  Candidate new_candidate = {
    .id = *num_candidates + 1,
    .name = name,
    .votes = 0
  };

  candidates[*num_candidates] = new_candidate;
  (*num_candidates)++;
}

void add_voter(Voter *voters, int *num_voters) {
  char name[20];
  printf("Enter the name of the voter: ");
  scanf("%s", name);

  char password[20];
  printf("Enter the password: ");
  scanf("%s", password);

  Voter new_voter = {
    .id = *num_voters + 1,
    .name = name,
    .password = password,
    .votes = 0
  };

  voters[*num_voters] = new_voter;
  (*num_voters)++;
}

void vote(Voter *voters, Candidate *candidates, int num_candidates, int num_voters) {
  int voter_id = get_int("Enter the voter ID: ");
  int candidate_id = get_int("Enter the candidate ID: ");

  if (voter_id > num_voters || candidate_id > num_candidates) {
    printf("Invalid input\n");
    return;
  }

  Voter *voter = &voters[voter_id - 1];
  Candidate *candidate = &candidates[candidate_id - 1];

  if (strcmp(voter->password, candidate->name) == 0) {
    voter->votes++;
    candidate->votes++;
    printf("Vote successfully casted\n");
  } else {
    printf("Invalid password\n");
  }
}

void show_results(Candidate *candidates, int num_candidates) {
  printf("Candidate ID\tName\tVotes\n");
  for (int i = 0; i < num_candidates; i++) {
    printf("%d\t%s\t%d\n", candidates[i].id, candidates[i].name, candidates[i].votes);
  }
}

int get_int(char *prompt) {
  int input;
  printf(prompt);
  scanf("%d", &input);
  return input;
}