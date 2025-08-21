//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define LOGFILE "event_log.txt"
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char username[30];
    int status; // 0: disconnected, 1: connected
} Player;

Player players[MAX_PLAYERS];
int player_count = 0;

void log_event(const char *event_message) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (!log_file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event_message);
    fclose(log_file);
}

void connect_player(const char *username) {
    if (player_count >= MAX_PLAYERS) {
        log_event("Connection attempt failed: Maximum player limit reached.");
        printf("Cannot connect. Maximum players reached.\n");
        return;
    }

    players[player_count].id = player_count + 1;
    strncpy(players[player_count].username, username, sizeof(players[player_count].username) - 1);
    players[player_count].status = 1;
    log_event(username);
    player_count++;

    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "Player %s (ID: %d) connected.", username, player_count);
    log_event(message);
}

void disconnect_player(int player_id) {
    if (player_id < 1 || player_id > player_count) {
        log_event("Disconnection attempt failed: Invalid player ID.");
        printf("Invalid player ID.\n");
        return;
    }

    players[player_id - 1].status = 0;
    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "Player %s (ID: %d) disconnected.", players[player_id - 1].username, player_id);
    log_event(message);
}

void player_action(int player_id, const char *action) {
    if (player_id < 1 || player_id > player_count || players[player_id - 1].status != 1) {
        log_event("Action attempt failed: Invalid player ID or player not connected.");
        printf("Invalid player ID or player disconnected.\n");
        return;
    }

    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "Player %s (ID: %d) performed action: %s.", players[player_id - 1].username, player_id, action);
    log_event(message);
}

void show_players() {
    printf("Current Players:\n");
    for (int i = 0; i < player_count; i++) {
        printf("ID: %d, Username: %s, Status: %s\n", players[i].id, players[i].username, players[i].status ? "Connected" : "Disconnected");
    }
}

int main() {
    char command[BUFFER_SIZE];
    printf("Welcome to the Multiplayer Event Logger!\n");

    while (1) {
        printf("\nEnter a command (connect <username>, disconnect <id>, action <id> <action>, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "connect ", 8) == 0) {
            connect_player(command + 8);
        } else if (strncmp(command, "disconnect ", 11) == 0) {
            int id = atoi(command + 11);
            disconnect_player(id);
        } else if (strncmp(command, "action ", 7) == 0) {
            int id;
            char action[BUFFER_SIZE];
            sscanf(command + 7, "%d %[^\n]", &id, action);
            player_action(id, action);
        } else if (strcmp(command, "list") == 0) {
            show_players();
        } else if (strcmp(command, "exit") == 0) {
            log_event("Server shutting down.");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}