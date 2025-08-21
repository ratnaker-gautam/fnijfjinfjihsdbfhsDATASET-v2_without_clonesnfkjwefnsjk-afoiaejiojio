//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGES 100

typedef struct {
    char player_name[50];
    int message_count;
} player_data_t;

player_data_t players[MAX_PLAYERS];

int main(void) {
    int i, j, k;
    char line[256];
    char player_name[50];
    int message_count;

    // Initialize player data
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_name[0] = '\0';
        players[i].message_count = 0;
    }

    // Open log file
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return 1;
    }

    // Read log file line by line
    while (fgets(line, 256, log_file) != NULL) {
        // Check if line is a player message
        if (sscanf(line, "%s %d", player_name, &message_count) == 2) {
            // Find player index
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (strcmp(players[i].player_name, player_name) == 0) {
                    break;
                }
            }

            // Update player data
            players[i].message_count += message_count;

            // Print player data
            for (j = 0; j < MAX_PLAYERS; j++) {
                if (j != i) {
                    printf("%d: %s (%d messages)\n", j, players[j].player_name, players[j].message_count);
                }
            }
        }
    }

    // Print final player data
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("%d: %s (%d messages)\n", i, players[i].player_name, players[i].message_count);
    }

    // Close log file
    fclose(log_file);

    return 0;
}