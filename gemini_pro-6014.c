//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOWERS 3
#define MAX_DISKS 9

typedef struct {
  int num_disks;
  int disks[MAX_DISKS];
} tower;

void print_towers(tower towers[]) {
  for (int i = 0; i < MAX_TOWERS; i++) {
    printf("Tower %d: ", i + 1);
    for (int j = 0; j < towers[i].num_disks; j++) {
      printf("%d ", towers[i].disks[j]);
    }
    printf("\n");
  }
}

void move_disk(tower *from, tower *to) {
  to->disks[to->num_disks++] = from->disks[--from->num_disks];
}

int solve_tower_of_hanoi(tower towers[], int num_disks) {
  if (num_disks == 0) {
    return 0;
  }

  int num_moves = 0;

  num_moves += solve_tower_of_hanoi(towers, num_disks - 1);
  move_disk(&towers[0], &towers[1]);
  num_moves++;
  num_moves += solve_tower_of_hanoi(towers, num_disks - 1);

  return num_moves;
}

int main() {
  tower towers[MAX_TOWERS];

  for (int i = 0; i < MAX_TOWERS; i++) {
    towers[i].num_disks = 0;
  }

  int num_disks;
  printf("Enter the number of disks: ");
  scanf("%d", &num_disks);

  for (int i = 0; i < num_disks; i++) {
    towers[0].disks[i] = num_disks - i;
    towers[0].num_disks++;
  }

  print_towers(towers);

  int num_moves = solve_tower_of_hanoi(towers, num_disks);

  printf("Number of moves: %d\n", num_moves);

  print_towers(towers);

  return 0;
}