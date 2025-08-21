//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
  srand(time(NULL));

  printf("Welcome to the unique C Rogue-like Game with Procedural Generation!\n");

  int dungeonSize = 10;
  int numLevels = 5;
  int roomsPerLevel = 5;

  int level = 1;
  int room = 1;

  while (level <= numLevels) {
    int numRooms = rand() % roomsPerLevel;

    for (int i = 0; i < numRooms; i++) {
      int x = rand() % dungeonSize;
      int y = rand() % dungeonSize;

      printf("Creating room at (%d, %d)\n", x, y);

      int numEnemies = rand() % 5;

      for (int j = 0; j < numEnemies; j++) {
        int enemyType = rand() % 4;

        switch (enemyType) {
          case 0:
            printf("Creating enemy at (%d, %d)\n", x, y);
            break;
          case 1:
            printf("Creating boss at (%d, %d)\n", x, y);
            break;
          case 2:
            printf("Creating friendly NPC at (%d, %d)\n", x, y);
            break;
          case 3:
            printf("Creating trap at (%d, %d)\n", x, y);
            break;
        }
      }
    }

    printf("Level %d complete\n", level);
    level++;
  }

  printf("Dungeon complete\n");

  return 0;
}