//Gemma-7B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define NUM_PLAYER 2

typedef struct Player {
  char name[20];
  int score;
  struct Node *next;
} Player;

typedef struct Node {
  Player *player;
  struct Node *next;
} Node;

Node *head = NULL;

void insertPlayer(char *name) {
  Player *newPlayer = malloc(sizeof(Player));
  strcpy(newPlayer->name, name);
  newPlayer->score = 0;
  newPlayer->next = NULL;

  if (head == NULL) {
    head = malloc(sizeof(Node));
    head->player = newPlayer;
    head->next = NULL;
  } else {
    Node *newNode = malloc(sizeof(Node));
    newNode->player = newPlayer;
    newNode->next = NULL;
    head->next = newNode;
    head = newNode;
  }
}

void playGame() {
  int round = 1;
  while (round <= 3) {
    for (Node *currNode = head; currNode; currNode = currNode->next) {
      int roll1 = rand() % 6 + 1;
      int roll2 = rand() % 6 + 1;
      int total = roll1 + roll2;
      currNode->player->score += total;
    }

    round++;
  }

  printScore();
}

void printScore() {
  printf("=== Game Over! ===\n");
  for (Node *currNode = head; currNode; currNode = currNode->next) {
    printf("%s: %d\n", currNode->player->name, currNode->player->score);
  }
}

int main() {
  insertPlayer("Alice");
  insertPlayer("Bob");

  playGame();

  return 0;
}