//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct card {
  char suit;
  char rank;
};

typedef struct card Card;

typedef enum {
  SUIT_SPADES, SUIT_HEARTS, SUIT_CLUBS, SUIT_DIAMONDS
} Suit;

typedef enum {
  RANK_ACE, RANK_TWO, RANK_THREE, RANK_FOUR, RANK_FIVE, RANK_SIX, RANK_SEVEN,
  RANK_EIGHT, RANK_NINE, RANK_TEN, RANK_JACK, RANK_QUEEN, RANK_KING
} Rank;

struct game {
  Card hand1[5];
  Card hand2[5];
  int num_rounds;
  int winner;
};

struct player {
  int id;
  Card hand[5];
  int num_rounds;
  int winner;
};

int main() {
  struct game game;
  struct player player1, player2;
  int num_players;

  scanf("%d", &num_players);
  game.num_rounds = num_players - 1;

  player1.id = 1;
  player2.id = 2;

  for (int i = 0; i < 5; i++) {
    scanf("%c %c", &game.hand1[i].suit, &game.hand1[i].rank);
    scanf("%c %c", &game.hand2[i].suit, &game.hand2[i].rank);
  }

  for (int i = 0; i < 5; i++) {
    scanf("%c %c", &player1.hand[i].suit, &player1.hand[i].rank);
    scanf("%c %c", &player2.hand[i].suit, &player2.hand[i].rank);
  }

  game.winner = play_game(&game, &player1, &player2);

  printf("Game over. Winner is player %d.\n", game.winner);

  return 0;
}

int play_game(struct game *game, struct player *player1, struct player *player2) {
  int num_rounds = game->num_rounds;

  for (int i = 0; i < num_rounds; i++) {
    if (i == num_rounds - 1) {
      printf("Final round.\n");
      break;
    } else {
      printf("Round %d.\n", i + 1);
    }

    if (player1->id == 1) {
      printf("Player 1's turn.\n");
      print_hand(player1->hand);
      printf("Player 2's turn.\n");
      print_hand(player2->hand);
    } else {
      printf("Player 2's turn.\n");
      print_hand(player2->hand);
      printf("Player 1's turn.\n");
      print_hand(player1->hand);
    }

    int winner = compare_hands(player1->hand, player2->hand);
    if (winner == 0) {
      printf("Draw.\n");
    } else {
      player1->winner = winner == 1? 1 : 2;
      player2->winner = winner == 2? 1 : 2;
    }

    if (winner == 1) {
      printf("Player 1 wins this round.\n");
    } else {
      printf("Player 2 wins this round.\n");
    }

    if (player1->id == 1) {
      printf("Player 1's hand:\n");
      print_hand(player1->hand);
      printf("Player 2's hand:\n");
      print_hand(player2->hand);
    } else {
      printf("Player 2's hand:\n");
      print_hand(player2->hand);
      printf("Player 1's hand:\n");
      print_hand(player1->hand);
    }

    if (player1->winner == 1 || player2->winner == 1) {
      printf("Player 1 is the winner!\n");
      break;
    }

    if (player1->winner == 2 || player2->winner == 2) {
      printf("Player 2 is the winner!\n");
      break;
    }

    player1->num_rounds++;
    player2->num_rounds++;
  }

  return player1->winner;
}

void print_hand(Card *hand) {
  for (int i = 0; i < 5; i++) {
    printf("%c%c ", hand[i].suit, hand[i].rank);
  }
  printf("\n");
}

int compare_hands(Card *hand1, Card *hand2) {
  int rank1 = hand1[0].rank - '2';
  int rank2 = hand2[0].rank - '2';

  if (rank1 == rank2) {
    for (int i = 1; i < 5; i++) {
      int r1 = hand1[i].rank - '2';
      int r2 = hand2[i].rank - '2';
      if (r1 == r2) {
        continue;
      } else {
        if (r1 > r2) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  } else {
    return rank1 > rank2? 1 : 2;
  }
}