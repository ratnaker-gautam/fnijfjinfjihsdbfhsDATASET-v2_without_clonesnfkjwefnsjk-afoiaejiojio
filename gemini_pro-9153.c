//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 5

int main(void) {
  int n;
  char *towers[3] = {"A", "B", "C"};
  char *path[2 * N + 1];
  int path_len = 0;

  printf("How many disks? ");
  scanf("%d", &n);

  if (n <= 0 || n > N) {
    printf("Invalid number of disks.\n");
    return 1;
  }

  printf("Yay! Let's play the Tower of Hanoi with %d disks.\n", n);

  tower_of_hanoi(n, towers[0], towers[1], towers[2], path, &path_len);

  printf("Congratulations! You've solved the Tower of Hanoi with %d disks.\n", n);
  printf("Here's the path you took: ");
  for (int i = 0; i < path_len; i++) {
    printf("%s ", path[i]);
  }
  printf("\n");

  return 0;
}

void tower_of_hanoi(int n, char *source, char *dest, char *aux, char *path[], int *path_len) {
  if (n == 1) {
    move_disk(source, dest, path, path_len);
    return;
  }

  tower_of_hanoi(n - 1, source, aux, dest, path, path_len);
  move_disk(source, dest, path, path_len);
  tower_of_hanoi(n - 1, aux, dest, source, path, path_len);
}

void move_disk(char *source, char *dest, char *path[], int *path_len) {
  printf("Moving disk from %s to %s\n", source, dest);
  path[*path_len] = malloc(strlen(source) + strlen(dest) + 3);
  sprintf(path[*path_len], "%s -> %s", source, dest);
  (*path_len)++;
}