//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOWERS 10
#define MAX_DISKS 10
#define MAX_MOVES 100

typedef struct {
  int num_disks;
  int disks[MAX_DISKS];
} tower_t;

typedef struct {
  int num_towers;
  tower_t towers[MAX_TOWERS];
} state_t;

typedef struct {
  int num_moves;
  state_t states[MAX_MOVES];
} solution_t;

// Print a tower
void print_tower(tower_t *tower) {
  for (int i = tower->num_disks - 1; i >= 0; i--) {
    printf("%d ", tower->disks[i]);
  }
  printf("\n");
}

// Print a state
void print_state(state_t *state) {
  for (int i = 0; i < state->num_towers; i++) {
    printf("Tower %d: ", i + 1);
    print_tower(&state->towers[i]);
  }
  printf("\n");
}

// Print a solution
void print_solution(solution_t *solution) {
  for (int i = 0; i < solution->num_moves; i++) {
    printf("Move %d:\n", i + 1);
    print_state(&solution->states[i]);
  }
}

// Check if a state is valid
int is_valid_state(state_t *state) {
  for (int i = 0; i < state->num_towers; i++) {
    for (int j = 0; j < state->towers[i].num_disks; j++) {
      for (int k = j + 1; k < state->towers[i].num_disks; k++) {
        if (state->towers[i].disks[j] > state->towers[i].disks[k]) {
          return 0;
        }
      }
    }
  }
  return 1;
}

// Check if a solution is valid
int is_valid_solution(solution_t *solution) {
  for (int i = 0; i < solution->num_moves; i++) {
    if (!is_valid_state(&solution->states[i])) {
      return 0;
    }
  }
  return 1;
}

// Find a solution to the Tower of Hanoi problem
solution_t *solve_tower_of_hanoi(int num_disks, int num_towers) {
  // Create a new solution
  solution_t *solution = malloc(sizeof(solution_t));
  solution->num_moves = 0;

  // Create the initial state
  state_t *state = malloc(sizeof(state_t));
  state->num_towers = num_towers;
  for (int i = 0; i < num_towers; i++) {
    state->towers[i].num_disks = 0;
  }
  state->towers[0].num_disks = num_disks;
  for (int i = 0; i < num_disks; i++) {
    state->towers[0].disks[i] = num_disks - i;
  }

  // Add the initial state to the solution
  solution->states[solution->num_moves++] = *state;

  // Solve the problem recursively
  if (num_disks > 1) {
    // Move the top disk from the first tower to the second tower
    state = malloc(sizeof(state_t));
    *state = solution->states[solution->num_moves - 1];
    state->towers[1].disks[state->towers[1].num_disks++] = state->towers[0].disks[state->towers[0].num_disks - 1];
    state->towers[0].num_disks--;
    solution->states[solution->num_moves++] = *state;

    // Solve the problem recursively for the first tower and the second tower
    solution_t *sub_solution = solve_tower_of_hanoi(num_disks - 1, num_towers);
    for (int i = 0; i < sub_solution->num_moves; i++) {
      solution->states[solution->num_moves++] = sub_solution->states[i];
    }
    free(sub_solution);

    // Move the top disk from the second tower to the third tower
    state = malloc(sizeof(state_t));
    *state = solution->states[solution->num_moves - 1];
    state->towers[2].disks[state->towers[2].num_disks++] = state->towers[1].disks[state->towers[1].num_disks - 1];
    state->towers[1].num_disks--;
    solution->states[solution->num_moves++] = *state;

    // Solve the problem recursively for the second tower and the third tower
    sub_solution = solve_tower_of_hanoi(num_disks - 1, num_towers);
    for (int i = 0; i < sub_solution->num_moves; i++) {
      solution->states[solution->num_moves++] = sub_solution->states[i];
    }
    free(sub_solution);
  }

  // Return the solution
  return solution;
}

// Main function
int main() {
  // Get the number of disks and towers from the user
  int num_disks, num_towers;
  printf("Enter the number of disks: ");
  scanf("%d", &num_disks);
  printf("Enter the number of towers: ");
  scanf("%d", &num_towers);

  // Solve the Tower of Hanoi problem
  solution_t *solution = solve_tower_of_hanoi(num_disks, num_towers);

  // Print the solution
  printf("Solution:\n");
  print_solution(solution);

  // Free the solution
  free(solution);

  return 0;
}