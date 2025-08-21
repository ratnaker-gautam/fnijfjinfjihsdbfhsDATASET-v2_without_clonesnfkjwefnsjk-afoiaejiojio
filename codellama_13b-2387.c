//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: surprised
void main() {
  int numDisks = 4;
  int srcPeg = 1;
  int destPeg = 2;
  int auxPeg = 3;
  int totalMoves = 0;
  int moveCount = 1;

  // Print the initial state of the disks
  printf("Initial state:\n");
  printTower(numDisks, srcPeg, destPeg, auxPeg);

  // Start the game
  while (numDisks > 0) {
    // Move the top disk from the source peg to the destination peg
    moveDisk(srcPeg, destPeg, numDisks);
    totalMoves++;
    moveCount++;

    // Print the current state of the disks
    printf("Move %d:\n", moveCount);
    printTower(numDisks, srcPeg, destPeg, auxPeg);

    // Check if the game is over
    if (numDisks == 1) {
      printf("Game over! Total moves: %d\n", totalMoves);
      break;
    }

    // Move the remaining disks
    if (numDisks > 1) {
      // Move the top disk from the source peg to the auxiliary peg
      moveDisk(srcPeg, auxPeg, numDisks - 1);
      totalMoves++;
      moveCount++;

      // Print the current state of the disks
      printf("Move %d:\n", moveCount);
      printTower(numDisks - 1, srcPeg, destPeg, auxPeg);

      // Move the top disk from the auxiliary peg to the destination peg
      moveDisk(auxPeg, destPeg, numDisks - 1);
      totalMoves++;
      moveCount++;

      // Print the current state of the disks
      printf("Move %d:\n", moveCount);
      printTower(numDisks - 1, srcPeg, destPeg, auxPeg);
    }

    // Move the top disk from the destination peg to the source peg
    moveDisk(destPeg, srcPeg, numDisks);
    totalMoves++;
    moveCount++;

    // Print the current state of the disks
    printf("Move %d:\n", moveCount);
    printTower(numDisks, srcPeg, destPeg, auxPeg);
  }
}

void printTower(int numDisks, int srcPeg, int destPeg, int auxPeg) {
  printf("  %d", numDisks);
  if (numDisks > 0) {
    printf(": ");
    if (srcPeg == 1) {
      printf("Src ");
    }
    if (destPeg == 2) {
      printf("Dest ");
    }
    if (auxPeg == 3) {
      printf("Aux ");
    }
  }
  printf("\n");
}

void moveDisk(int fromPeg, int toPeg, int numDisks) {
  if (numDisks > 0) {
    printf("Move disk %d from %c to %c\n", numDisks, fromPeg + 'A', toPeg + 'A');
  }
}