//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int x_pos;
    int y_pos;
    int health;
} Player;

void start_game(Player player) {
    printf("Welcome to the Space Adventure! You are %s.\n", player.name);
    printf("Your health is %d and you are at coordinates (%d, %d)\n", player.health, player.x_pos, player.y_pos);
    printf("You can move by typing'move X Y' where X and Y are coordinates you want to move to.\n");
    printf("You can attack by typing 'attack'\n");
    printf("What do you want to do?\n");
}

void move(Player player, char* command) {
    char x[3], y[3];
    strncpy(x, command, 2);
    x[2] = '\0';
    strncpy(y, &command[3], 2);
    y[2] = '\0';
    int x_move, y_move;
    sscanf(x, "%d", &x_move);
    sscanf(y, "%d", &y_move);
    if (x_move < 0 || y_move < 0 || x_move >= 100 || y_move >= 100) {
        printf("Invalid move!\n");
    } else {
        player.x_pos += x_move;
        player.y_pos += y_move;
        printf("You moved to coordinates (%d, %d)\n", player.x_pos, player.y_pos);
    }
}

void attack(Player player, char* command) {
    if (player.health > 0) {
        printf("You attacked!\n");
    } else {
        printf("You can't attack because your health is 0!\n");
    }
}

int main() {
    Player player;
    strcpy(player.name, "Player");
    player.x_pos = 50;
    player.y_pos = 50;
    player.health = 100;
    start_game(player);
    while (1) {
        char command[100];
        printf("What do you want to do?\n");
        fgets(command, 100, stdin);
        char* token = strtok(command, " ");
        while (token!= NULL) {
            if (strcmp(token, "move") == 0) {
                token = strtok(NULL, " ");
                move(player, token);
            } else if (strcmp(token, "attack") == 0) {
                token = strtok(NULL, " ");
                attack(player, token);
            } else {
                printf("Invalid command!\n");
            }
            token = strtok(NULL, " ");
        }
    }
    return 0;
}