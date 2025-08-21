//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 52

typedef struct Player {
    char name[50];
    int chips;
} Player;

typedef struct Deck {
    char cards[MAX_CARDS];
    int num_cards;
} Deck;

typedef struct Game {
    Player players[MAX_PLAYERS];
    int num_players;
    Deck deck;
} Game;

void shuffle_deck(Deck* deck) {
    srand(time(NULL));
    for (int i = MAX_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal_cards(Deck* deck, Player* players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < 2; j++) {
            int card_index = rand() % MAX_CARDS;
            players[i].chips += deck->cards[card_index] - '0';
            deck->num_cards--;
            printf("%s received %d\n", players[i].name, deck->cards[card_index] - '0');
        }
        printf("%s's hand: %d, %d\n", players[i].name, players[i].chips, deck->num_cards);
    }
}

int main() {
    Game game;
    game.num_players = 0;
    game.deck.cards[0] = 'A'; game.deck.cards[1] = 'B';
    game.deck.cards[2] = 'C'; game.deck.cards[3] = 'D';
    game.deck.cards[4] = 'E'; game.deck.cards[5] = 'F';
    game.deck.cards[6] = 'G'; game.deck.cards[7] = 'H';
    game.deck.cards[8] = 'I'; game.deck.cards[9] = 'J';
    game.deck.cards[10] = 'K'; game.deck.cards[11] = 'L';
    game.deck.cards[12] = 'M'; game.deck.cards[13] = 'N';
    game.deck.cards[14] = 'O'; game.deck.cards[15] = 'P';
    game.deck.cards[16] = 'Q'; game.deck.cards[17] = 'R';
    game.deck.cards[18] = 'S'; game.deck.cards[19] = 'T';
    game.deck.cards[20] = 'U'; game.deck.cards[21] = 'V';
    game.deck.cards[22] = 'W'; game.deck.cards[23] = 'X';
    game.deck.cards[24] = 'Y'; game.deck.cards[25] = 'Z';
    game.deck.cards[26] = '0'; game.deck.cards[27] = '1';
    game.deck.cards[28] = '2'; game.deck.cards[29] = '3';
    game.deck.cards[30] = '4'; game.deck.cards[31] = '5';
    game.deck.cards[32] = '6'; game.deck.cards[33] = '7';
    game.deck.cards[34] = '8'; game.deck.cards[35] = '9';
    game.deck.num_cards = 52;
    shuffle_deck(&game.deck);

    int num_players_input = 0;
    printf("How many players would you like? ");
    scanf("%d", &num_players_input);

    while (num_players_input < 1 || num_players_input > MAX_PLAYERS) {
        printf("Invalid number of players. Try again: ");
        scanf("%d", &num_players_input);
    }

    for (int i = 0; i < num_players_input; i++) {
        printf("Enter player %d's name: ", i + 1);
        scanf("%s", game.players[i].name);
    }

    printf("Dealing cards...\n");
    deal_cards(&game.deck, game.players, num_players_input);

    printf("Game over!\n");

    return 0;
}