//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: curious
// A Fleeting Glance into the World of Curious C Crafting

#include <stdio.h>
#include <stdlib.h>

// A Mysterious Array of Numbers, Guarded by a Sentinel
int enigma[] = {1, 7, 3, 12, 5, 9, 0, -1}; // Sentinel marks the end

int main() {
  // A Pointer, Nimbly Navigating the Numerical Realm
  int* voyager = &enigma[0];

  // A Loop, Unveiling the Enigmatic Sequence
  while (*voyager != -1) {
    printf("Discovered Number: %d\n", *voyager);
    voyager++; // Adventuring Further into the Array
  }

  // An Enigmatic Knight's Tour on the Chessboard
  int board[8][8] = {{1, 2, 3, 4, 5, 6, 7, 8},
                     {8, 7, 6, 5, 4, 3, 2, 1},
                     {7, 8, 1, 2, 3, 4, 5, 6},
                     {6, 7, 8, 1, 2, 3, 4, 5},
                     {5, 6, 7, 8, 1, 2, 3, 4},
                     {4, 5, 6, 7, 8, 1, 2, 3},
                     {3, 4, 5, 6, 7, 8, 1, 2},
                     {2, 3, 4, 5, 6, 7, 8, 1}};

  int x = 0, y = 0;  // Coordinates of the Knight's Current Position
  int moves = 0;    // Counting the Knight's Leaps

  // A Curious Dance, Exploring the Chessboard's Squares
  while (moves < 64) {
    // A Leap of Faith, Trying Possible Moves
    int dx[] = {1, 2, 2, 1, -1, -2, -2, -1};
    int dy[] = {2, 1, -1, -2, -2, -1, 1, 2};
    for (int i = 0; i < 8; i++) {
      int nx = x + dx[i];
      int ny = y + dy[i];
      if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8 && board[nx][ny] == 0) {
        // A Valid Move Found, Updating Position and Counting Moves
        x = nx;
        y = ny;
        board[x][y] = moves + 1;
        moves++;
        break;
      }
    }
  }

  // Unveiling the Knight's Traversed Path
  printf("\nKnight's Tour:\n");
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }

  // An Enchanting Farewell
  printf("\nFarewell, Curious Traveler! May Your Code Be Ever Swift and True.\n");

  return 0;
}