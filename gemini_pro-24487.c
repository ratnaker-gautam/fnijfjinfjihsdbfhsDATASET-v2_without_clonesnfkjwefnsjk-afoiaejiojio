//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 2
#define NUM_DICE 2
#define MAX_DICE_VALUE 6

typedef struct {
  int score;
  int turn_score;
} player_t;

typedef struct {
  int dice[NUM_DICE];
  int num_dice;
} roll_t;

void roll_dice(roll_t *roll) {
  for (int i = 0; i < roll->num_dice; i++) {
    roll->dice[i] = rand() % MAX_DICE_VALUE + 1;
  }
}

int calculate_score(roll_t *roll) {
  int score = 0;
  for (int i = 0; i < roll->num_dice; i++) {
    score += roll->dice[i];
  }
  return score;
}

void print_roll(roll_t *roll) {
  printf("You rolled: ");
  for (int i = 0; i < roll->num_dice; i++) {
    printf("%d ", roll->dice[i]);
  }
  printf("\n");
}

void print_player(player_t *player) {
  printf("Player %d: Score: %d, Turn Score: %d\n", player->score, player->turn_score);
}

int main() {
  srand(time(NULL));

  player_t players[NUM_PLAYERS];
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i].score = 0;
    players[i].turn_score = 0;
  }

  int current_player = 0;
  while (1) {
    roll_t roll;
    roll.num_dice = NUM_DICE;
    roll_dice(&roll);
    print_roll(&roll);

    int score = calculate_score(&roll);
    players[current_player].turn_score += score;

    if (score == 7) {
      players[current_player].turn_score = 0;
    } else if (players[current_player].turn_score >= 100) {
      players[current_player].score += players[current_player].turn_score;
      players[current_player].turn_score = 0;
      if (players[current_player].score >= 100) {
        printf("Player %d wins!\n", current_player + 1);
        break;
      }
    }

    print_player(&players[current_player]);

    current_player = (current_player + 1) % NUM_PLAYERS;
  }

  return 0;
}