//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node;

typedef struct player {
    char name[50];
    int score;
    struct node *root;
} player;

player players[4];

void insert(node **root, int data) {
    if (*root == NULL) {
        *root = (node *)malloc(sizeof(node));
        (*root)->data = data;
        (*root)->left = NULL;
        (*root)->right = NULL;
    } else if (data < (*root)->data) {
        insert(&(*root)->left, data);
    } else {
        insert(&(*root)->right, data);
    }
}

void print_tree(node *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    print_tree(root->left);
    print_tree(root->right);
}

void print_players() {
    for (int i = 0; i < 4; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void play_game() {
    int player_turn = 0;
    int number;

    while (1) {
        printf("%s's turn:\n", players[player_turn].name);
        scanf("%d", &number);

        if (number == -1) {
            break;
        }

        insert(&players[player_turn].root, number);

        if (players[player_turn].root->data == 100) {
            players[player_turn].score++;
            printf("%s won!\n", players[player_turn].name);
            print_players();
            return;
        }

        player_turn = (player_turn + 1) % 4;
    }

    printf("Game over!\n");
    print_players();
}

int main() {
    strcpy(players[0].name, "Player 1");
    strcpy(players[1].name, "Player 2");
    strcpy(players[2].name, "Player 3");
    strcpy(players[3].name, "Player 4");

    for (int i = 0; i < 4; i++) {
        players[i].score = 0;
        players[i].root = NULL;
    }

    play_game();

    return 0;
}