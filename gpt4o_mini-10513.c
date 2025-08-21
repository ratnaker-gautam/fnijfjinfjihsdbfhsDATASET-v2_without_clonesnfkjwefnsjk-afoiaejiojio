//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PLAYERS 5
#define MAX_INPUT_SIZE 1024
#define MAX_CMD_SIZE 100

typedef struct {
    int pid;
    char name[30];
} Player;

Player players[MAX_PLAYERS];
int player_count = 0;

void add_player(char *name) {
    if (player_count < MAX_PLAYERS) {
        players[player_count].pid = getpid();
        strncpy(players[player_count].name, name, sizeof(players[player_count].name) - 1);
        players[player_count].name[sizeof(players[player_count].name) - 1] = '\0';
        player_count++;
    } else {
        printf("Maximum player limit reached.\n");
    }
}

void display_players() {
    printf("Current Players:\n");
    for (int i = 0; i < player_count; i++) {
        printf("Player %d: %s (PID: %d)\n", i + 1, players[i].name, players[i].pid);
    }
}

void execute_command(char *command) {
    char *argv[MAX_CMD_SIZE];
    int argc = 0;

    argv[argc] = strtok(command, " ");
    while (argv[argc] && argc < MAX_CMD_SIZE - 1) {
        argc++;
        argv[argc] = strtok(NULL, " ");
    }
    argv[argc] = NULL;

    if (fork() == 0) { // Child process
        if (execvp(argv[0], argv) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        wait(NULL);
    }
}

void prompt_user() {
    char input[MAX_INPUT_SIZE];
    while (1) {
        printf("multiplayer_shell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "") == 0) continue; // Ignore empty input

        // Handle special commands
        if (strncmp(input, "add_player ", 11) == 0) {
            add_player(input + 11);
        } else if (strcmp(input, "list_players") == 0) {
            display_players();
        } else {
            execute_command(input);
        }
    }
}

int main() {
    signal(SIGINT, SIG_IGN); // Ignore Ctrl+C for shell's control
    printf("Welcome to the Multiplayer Shell!\n");
    prompt_user();
    return 0;
}