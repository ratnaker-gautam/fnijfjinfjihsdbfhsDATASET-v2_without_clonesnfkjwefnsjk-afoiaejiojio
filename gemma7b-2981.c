//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vote(char);
void tally(void);

char candidate_list[] = {'A', 'B', 'C', 'D'};
int votes[4] = {0};

int main() {
  int i;
  char choice;

  // Seed the RNG for randomness
  srand(time(NULL));

  // Simulate the election
  for (i = 0; i < 1000; i++) {
    // Get the voter's choice
    choice = candidate_list[rand() % 3];

    // Vote
    vote(choice);

    // Tally
    tally();
  }

  // Print the results
  printf("The winner is: %c\n", candidate_list[votes[0]]);

  return 0;
}

void vote(char candidate) {
  int i;

  for (i = 0; i < 4; i++) {
    if (candidate_list[i] == candidate) {
      votes[i]++;
    }
  }
}

void tally(void) {
  int i;

  for (i = 0; i < 4; i++) {
    printf("%c has received %d votes\n", candidate_list[i], votes[i]);
  }
}