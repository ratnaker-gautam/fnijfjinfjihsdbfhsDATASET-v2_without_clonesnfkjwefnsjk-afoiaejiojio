//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_TILES 28
#define MAX_BOARD_SIZE 10
#define MAX_TILES_PER_HAND 7

typedef struct {
    int id;
    char letter;
    int points;
} Tile;

typedef struct {
    int id;
    char name[20];
    int score;
    Tile hand[MAX_TILES_PER_HAND];
} Player;

typedef struct {
    int id;
    Tile tiles[MAX_TILES];
    int num_tiles;
} Bag;

typedef struct {
    int id;
    int rows;
    int cols;
    Tile board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
} Board;

typedef struct {
    int id;
    Player players[MAX_PLAYERS];
    Bag bag;
    Board board;
} Game;

void print_tile(Tile tile) {
    printf("%c (%d)", tile.letter, tile.points);
}

void print_tiles(Tile tiles[], int num_tiles) {
    for (int i = 0; i < num_tiles; i++) {
        print_tile(tiles[i]);
        printf(" ");
    }
    printf("\n");
}

void print_player(Player player) {
    printf("%s (%d): ", player.name, player.score);
    print_tiles(player.hand, MAX_TILES_PER_HAND);
}

void print_players(Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        print_player(players[i]);
    }
}

void print_bag(Bag bag) {
    printf("Bag: ");
    print_tiles(bag.tiles, bag.num_tiles);
}

void print_board(Board board) {
    for (int i = 0; i < board.rows; i++) {
        for (int j = 0; j < board.cols; j++) {
            if (board.board[i][j].id == -1) {
                printf("  ");
            } else {
                print_tile(board.board[i][j]);
            }
        }
        printf("\n");
    }
}

void print_game(Game game) {
    printf("Game %d:\n", game.id);
    printf("Players:\n");
    print_players(game.players, MAX_PLAYERS);
    printf("Bag:\n");
    print_bag(game.bag);
    printf("Board:\n");
    print_board(game.board);
}

int main() {
    Game game;

    game.id = 1;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        game.players[i].id = i;
        sprintf(game.players[i].name, "Player %d", i);
        game.players[i].score = 0;
        for (int j = 0; j < MAX_TILES_PER_HAND; j++) {
            game.players[i].hand[j].id = -1;
        }
    }

    game.bag.id = 1;
    game.bag.num_tiles = 0;

    for (int i = 0; i < MAX_TILES; i++) {
        game.bag.tiles[i].id = i;
        game.bag.tiles[i].letter = 'A' + i;
        game.bag.tiles[i].points = i + 1;
        game.bag.num_tiles++;
    }

    game.board.id = 1;
    game.board.rows = MAX_BOARD_SIZE;
    game.board.cols = MAX_BOARD_SIZE;
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            game.board.board[i][j].id = -1;
        }
    }

    print_game(game);

    return 0;
}