//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
  char name[MAX_NAME_LENGTH];
  int score;
} Player;

void print_table(Player players[MAX_ROWS][MAX_COLS]) {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      printf("%s: %d\n", players[i][j].name, players[i][j].score);
    }
  }
}

void add_player(Player players[MAX_ROWS][MAX_COLS], char name[], int score) {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      if (strcmp(players[i][j].name, "") == 0) {
        strcpy(players[i][j].name, name);
        players[i][j].score = score;
        return;
      }
    }
  }
}

int main() {
  Player players[MAX_ROWS][MAX_COLS];
  char name[MAX_NAME_LENGTH];
  int score;

  // Initialize the table
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      strcpy(players[i][j].name, "");
      players[i][j].score = 0;
    }
  }

  // Add players to the table
  printf("Enter player name: ");
  scanf("%s", name);
  printf("Enter player score: ");
  scanf("%d", &score);
  add_player(players, name, score);

  printf("Current table:\n");
  print_table(players);

  return 0;
}