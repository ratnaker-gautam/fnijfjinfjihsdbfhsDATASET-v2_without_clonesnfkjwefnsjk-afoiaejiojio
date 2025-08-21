//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char *room[10];
int playerX[3] = {0, 0, 0};
int playerY[3] = {0, 0, 0};
int direction = 1;

void initialize_room() {
  room[0] = "You are in a dark, musty cave. There is a torch on the wall to your left.";
  room[1] = "You are in a dark, musty cave. There is a torch on the wall to your right.";
  room[2] = "You are in a dark, musty cave. There is a torch on the wall in front of you.";
  room[3] = "You are in a dark, musty cave. There is a torch on the wall to your left.";
  room[4] = "You are in a dark, musty cave. There is a torch on the wall to your right.";
  room[5] = "You are in a dark, musty cave. There is a torch on the wall in front of you.";
  room[6] = "You are in a dark, musty cave. There is a torch on the wall to your left.";
  room[7] = "You are in a dark, musty cave. There is a torch on the wall to your right.";
  room[8] = "You are in a dark, musty cave. There is a torch on the wall in front of you.";
  room[9] = "You are in a dark, musty cave. There is a torch on the wall to your left.";
}

int main() {
  initialize_room();
  int i;
  int c;

  while (1) {
    printf("%s\n", room[playerX[0]][playerY[0]]);
    printf("Enter 'n','s', 'e', 'w', or 'q' to move:\n");
    fflush(stdout);
    c = getchar();
    if (c == 'n') {
      if (playerY[0] > 0) {
        playerY[0]--;
      } else {
        printf("You cannot go any further north.\n");
      }
    } else if (c =='s') {
      if (playerY[0] < 2) {
        playerY[0]++;
      } else {
        printf("You cannot go any further south.\n");
      }
    } else if (c == 'e') {
      if (playerX[0] > 0) {
        playerX[0]--;
      } else {
        printf("You cannot go any further east.\n");
      }
    } else if (c == 'w') {
      if (playerX[0] < 2) {
        playerX[0]++;
      } else {
        printf("You cannot go any further west.\n");
      }
    } else if (c == 'q') {
      exit(0);
    } else {
      printf("Invalid command. Please try again.\n");
    }
  }

  return 0;
}