//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//array of walls
int walls[100][100];

//set the matrix of walls with a 1
void setWalls() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) { walls[i][j] = 1; }
  }
}

//remove walls
void removeWalls(int x, int y) {
  //up
  if (x > 0) walls[x - 1][y] = 0;
  //down
  if (x < 99) walls[x + 1][y] = 0;
  //left
  if (y > 0) walls[x][y - 1] = 0;
  //right
  if (y < 99) walls[x][y + 1] = 0;
}

//count the number of walls around a cell
int countWalls(int x, int y) {
  int count = 0;
  //up
  if (x > 0 && walls[x - 1][y]) count++;
  //down
  if (x < 99 && walls[x + 1][y]) count++;
  //left
  if (y > 0 && walls[x][y - 1]) count++;
  //right
  if (y < 99 && walls[x][y + 1]) count++;
  return count;
}

//main function
int main() {
  //seed the random number generator
  srand(time(NULL));

  //set all the walls
  setWalls();

  //remove walls
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      if (rand() % 100 < 25) { removeWalls(i, j); }
    }
  }

  //count the number of walls around each cell
  int wallCount[100][100];
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) { wallCount[i][j] = countWalls(i, j); }
  }

  //print the maze
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      if (walls[i][j]) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  return 0;
}