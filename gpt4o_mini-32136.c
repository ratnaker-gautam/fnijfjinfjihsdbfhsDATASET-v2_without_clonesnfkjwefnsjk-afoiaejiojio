//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define MAX_USERNAME_LENGTH 32
#define MAX_PATH_LENGTH 256

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    long space_freed;
} Player;

Player players[MAX_PLAYERS];
int player_count = 0;
pthread_mutex_t lock;

void analyze_directory(const char *path, Player *player) {
    struct dirent *entry;
    struct stat file_stat;
    long total_space_freed = 0;

    DIR *dp = opendir(path);
    if (dp == NULL) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dp))) {
        char full_path[MAX_PATH_LENGTH];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        if (stat(full_path, &file_stat) == 0) {
            if (S_ISREG(file_stat.st_mode) && file_stat.st_size > 1024 * 1024) { // Larger than 1MB
                printf("%s found: %s (Size: %ld bytes)\n", player->username, full_path, file_stat.st_size);
                total_space_freed += file_stat.st_size;

                // Simulating file deletion
                if (remove(full_path) == 0) {
                    printf("%s deleted: %s\n", player->username, full_path);
                }
            }
        }
    }
    closedir(dp);

    pthread_mutex_lock(&lock);
    player->space_freed += total_space_freed;
    pthread_mutex_unlock(&lock);
}

void *player_thread(void *arg) {
    Player *player = (Player *)arg;
    printf("%s is analyzing...\n", player->username);
    analyze_directory(".", player); // Analyze the current directory
    printf("%s has freed up %ld bytes of space.\n", player->username, player->space_freed);
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    printf("Welcome to the Disk Space Analyzer Multiplayer Game!\n");
    printf("Max players supported: %d\n", MAX_PLAYERS);
    
    // Player registration
    while (player_count < MAX_PLAYERS) {
        printf("Enter username for player %d (or type 'start' to begin): ", player_count + 1);
        char input[MAX_USERNAME_LENGTH + 5];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strcmp(input, "start") == 0) {
            break;
        }

        if (strlen(input) > MAX_USERNAME_LENGTH) {
            printf("Username too long, please try again.\n");
            continue;
        }

        strcpy(players[player_count].username, input);
        players[player_count].space_freed = 0;
        player_count++;
    }

    // Create player threads
    pthread_t threads[MAX_PLAYERS];
    for (int i = 0; i < player_count; i++) {
        if (pthread_create(&threads[i], NULL, player_thread, &players[i]) != 0) {
            perror("pthread_create");
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Determine the winner
    Player *winner = &players[0];
    for (int i = 1; i < player_count; i++) {
        if (players[i].space_freed > winner->space_freed) {
            winner = &players[i];
        }
    }
    
    printf("The winner is %s with %ld bytes freed!\n", winner->username, winner->space_freed);

    pthread_mutex_destroy(&lock);
    return 0;
}