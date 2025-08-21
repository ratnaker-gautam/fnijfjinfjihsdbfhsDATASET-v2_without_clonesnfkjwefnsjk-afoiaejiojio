//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_COLORS 16

typedef struct {
    int x, y;
    int color;
} Pixel;

typedef struct {
    char *name;
    int x, y;
    Pixel *pixels;
    int num_pixels;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void add_player(char *name) {
    if (num_players >= MAX_PLAYERS) {
        fprintf(stderr, "Error: Too many players.\n");
        return;
    }

    players[num_players].name = strdup(name);
    players[num_players].x = rand() % 100;
    players[num_players].y = rand() % 100;
    players[num_players].pixels = NULL;
    players[num_players].num_pixels = 0;

    num_players++;
}

void remove_player(int index) {
    if (index < 0 || index >= num_players) {
        fprintf(stderr, "Error: Invalid player index.\n");
        return;
    }

    free(players[index].name);
    free(players[index].pixels);

    for (int i = index + 1; i < num_players; i++) {
        players[i - 1] = players[i];
    }

    num_players--;
}

void draw_pixel(int player_index, int x, int y, int color) {
    if (player_index < 0 || player_index >= num_players) {
        fprintf(stderr, "Error: Invalid player index.\n");
        return;
    }

    if (x < 0 || x >= 100 || y < 0 || y >= 100) {
        fprintf(stderr, "Error: Invalid pixel coordinates.\n");
        return;
    }

    if (color < 0 || color >= MAX_COLORS) {
        fprintf(stderr, "Error: Invalid color.\n");
        return;
    }

    Pixel *pixel = malloc(sizeof(Pixel));
    pixel->x = x;
    pixel->y = y;
    pixel->color = color;

    players[player_index].pixels = realloc(players[player_index].pixels, (players[player_index].num_pixels + 1) * sizeof(Pixel));
    players[player_index].pixels[players[player_index].num_pixels++] = *pixel;
}

void send_pixel(int player_index, int x, int y, int color) {
    // Send the pixel to other players.
}

void handle_input() {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)) {
        char *command = strtok(buffer, " ");

        if (strcmp(command, "add") == 0) {
            char *name = strtok(NULL, " ");
            add_player(name);
        } else if (strcmp(command, "remove") == 0) {
            int index = atoi(strtok(NULL, " "));
            remove_player(index);
        } else if (strcmp(command, "draw") == 0) {
            int player_index = atoi(strtok(NULL, " "));
            int x = atoi(strtok(NULL, " "));
            int y = atoi(strtok(NULL, " "));
            int color = atoi(strtok(NULL, " "));
            draw_pixel(player_index, x, y, color);
        } else if (strcmp(command, "send") == 0) {
            int player_index = atoi(strtok(NULL, " "));
            int x = atoi(strtok(NULL, " "));
            int y = atoi(strtok(NULL, " "));
            int color = atoi(strtok(NULL, " "));
            send_pixel(player_index, x, y, color);
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            fprintf(stderr, "Error: Invalid command.\n");
        }
    }
}

int main() {
    srand(time(NULL));

    // Add some initial players.
    add_player("Player 1");
    add_player("Player 2");
    add_player("Player 3");

    // Handle input from the user.
    handle_input();

    // Clean up.
    for (int i = 0; i < num_players; i++) {
        free(players[i].name);
        free(players[i].pixels);
    }

    return 0;
}