//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: random
// Hail to the King, baby!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The king's court, where all the magic happens
enum Errors {
  KING_IS_NOT_AMUSED,
  JESTER_IS_TOO_FUNNY,
  WIZARD_IS_NOT_POWERFUL_ENOUGH,
  QUEEN_IS_NOT_HAPPY,
  KNIGHT_IS_TOO_BRAVE,
  DRAGON_IS_TOO_FIERCE,
  PRINCESS_IS_TOO_BEAUTIFUL,
  JAILER_IS_TOO_MEAN,
  EXECUTIONER_IS_TOO_EFFICIENT,
  KINGDOM_IS_TOO_SMALL
};

// The king's wrath, unleashed upon those who displease him
void HandleError(enum Errors error) {
  switch (error) {
    case KING_IS_NOT_AMUSED:
      printf("The king is not amused. You are banished to the dungeon.\n");
      break;
    case JESTER_IS_TOO_FUNNY:
      printf("The jester is too funny. You are sent to the stocks.\n");
      break;
    case WIZARD_IS_NOT_POWERFUL_ENOUGH:
      printf("The wizard is not powerful enough. You are sent to the tower.\n");
      break;
    case QUEEN_IS_NOT_HAPPY:
      printf("The queen is not happy. You are thrown into the moat.\n");
      break;
    case KNIGHT_IS_TOO_BRAVE:
      printf("The knight is too brave. You are sent to the battlefield.\n");
      break;
    case DRAGON_IS_TOO_FIERCE:
      printf("The dragon is too fierce. You are sent to the dragon's lair.\n");
      break;
    case PRINCESS_IS_TOO_BEAUTIFUL:
      printf("The princess is too beautiful. You are sent to the harem.\n");
      break;
    case JAILER_IS_TOO_MEAN:
      printf("The jailer is too mean. You are sent to the dungeon.\n");
      break;
    case EXECUTIONER_IS_TOO_EFFICIENT:
      printf("The executioner is too efficient. You are sent to the gallows.\n");
      break;
    case KINGDOM_IS_TOO_SMALL:
      printf("The kingdom is too small. You are sent to the wilderness.\n");
      break;
  }
}

// The king's jester, always ready to make a fool of himself
void MakeKingLaugh(int attempts) {
  int i;
  for (i = 0; i < attempts; i++) {
    srand(time(NULL));
    int roll = rand() % 10;
    if (roll == 0) {
      HandleError(JESTER_IS_TOO_FUNNY);
      return;
    }
  }
  printf("The king laughs.\n");
}

// The wizard, trying to cast a spell
void CastSpell(int power) {
  int i;
  for (i = 0; i < 10; i++) {
    srand(time(NULL));
    int roll = rand() % 10;
    if (roll >= power) {
      HandleError(WIZARD_IS_NOT_POWERFUL_ENOUGH);
      return;
    }
  }
  printf("The spell is cast.\n");
}

int main() {
  // Let the games begin!

  // The king's jester tries to make the king laugh
  MakeKingLaugh(10);

  // The wizard tries to cast a spell
  CastSpell(5);

  return 0;
}