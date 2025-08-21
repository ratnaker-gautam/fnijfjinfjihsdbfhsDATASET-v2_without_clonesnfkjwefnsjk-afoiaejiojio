//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: grateful
#include <stdio.h>

int main() {
  int num_disks = 4;
  int source_rod = 1;
  int destination_rod = 3;
  int temp_rod = 2;

  printf("Grateful Tower of Hanoi Problem\n");
  printf("------------------------------\n");
  printf("Number of disks: %d\n", num_disks);
  printf("Source rod: %d\n", source_rod);
  printf("Destination rod: %d\n", destination_rod);
  printf("Temporary rod: %d\n", temp_rod);

  printf("Initial state:\n");
  print_tower(source_rod, destination_rod, temp_rod, num_disks);

  printf("Moving disks from %d to %d:\n", source_rod, destination_rod);
  move_disks(source_rod, destination_rod, temp_rod, num_disks);

  printf("Final state:\n");
  print_tower(source_rod, destination_rod, temp_rod, num_disks);

  return 0;
}

void print_tower(int source_rod, int destination_rod, int temp_rod, int num_disks) {
  int i;
  for (i = num_disks; i >= 1; i--) {
    printf("%d ", i);
    if (i == source_rod) {
      printf("source");
    } else if (i == destination_rod) {
      printf("destination");
    } else if (i == temp_rod) {
      printf("temp");
    } else {
      printf(" ");
    }
    printf("\n");
  }
}

void move_disks(int source_rod, int destination_rod, int temp_rod, int num_disks) {
  if (num_disks == 1) {
    printf("Move disk from %d to %d\n", source_rod, destination_rod);
  } else {
    move_disks(source_rod, temp_rod, destination_rod, num_disks - 1);
    printf("Move disk from %d to %d\n", source_rod, destination_rod);
    move_disks(temp_rod, destination_rod, source_rod, num_disks - 1);
  }
}