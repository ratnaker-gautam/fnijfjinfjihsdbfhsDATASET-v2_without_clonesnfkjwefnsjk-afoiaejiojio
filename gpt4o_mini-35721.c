//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define FILENAME_LEN 256

typedef struct {
    char filename[FILENAME_LEN];
    int player_id;
} PlayerData;

void *extract_metadata(void *data) {
    PlayerData *player_data = (PlayerData *)data;
    struct stat file_stat;
    
    if (stat(player_data->filename, &file_stat) != 0) {
        printf("Player %d: Error fetching metadata for file '%s'\n", player_data->player_id, player_data->filename);
        return NULL;
    }
    
    printf("Player %d: Metadata for file '%s':\n", player_data->player_id, player_data->filename);
    printf("          Size: %ld bytes\n", file_stat.st_size);
    printf("          Last Modified: %s", ctime(&file_stat.st_mtime));
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    PlayerData players[MAX_PLAYERS];
    char input[FILENAME_LEN];
    int active_players = 0;

    printf("Welcome to the Multiplayer Metadata Extractor!\n");
    printf("You can have up to %d players enter filenames.\n", MAX_PLAYERS);

    while (active_players < MAX_PLAYERS) {
        printf("Player %d, enter a filename (or 'exit' to finish): ", active_players + 1);
        fgets(input, FILENAME_LEN, stdin);
        
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        strncpy(players[active_players].filename, input, FILENAME_LEN);
        players[active_players].player_id = active_players + 1;

        if (pthread_create(&threads[active_players], NULL, extract_metadata, (void *)&players[active_players]) != 0) {
            printf("Error creating thread for player %d\n", active_players + 1);
            continue;
        }

        active_players++;
    }

    for (int i = 0; i < active_players; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have finished extracting metadata. Exiting...\n");
    return 0;
}