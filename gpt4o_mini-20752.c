//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_PLAYERS 5
#define MAX_FILENAME_LEN 256
#define MAX_VIRUS_SIGNS 10

typedef struct {
    char name[MAX_FILENAME_LEN];
} Player;

typedef struct {
    char virus_signatures[MAX_VIRUS_SIGNS][MAX_FILENAME_LEN];
    int num_signatures;
} VirusDatabase;

void initVirusDatabase(VirusDatabase *db) {
    // Simple virus signatures for demonstration purposes
    strcpy(db->virus_signatures[0], "UNWANTED_VIRUS_1");
    strcpy(db->virus_signatures[1], "MALWARE_SIG_2");
    db->num_signatures = 2;
}

void startScan(Player players[], int playerCount, VirusDatabase *db) {
    DIR *dir;
    struct dirent *entry;
    int foundVires = 0;

    printf("Starting the virus scan...\n");
    // Simulation: players contribute
    for (int i = 0; i < playerCount; i++) {
        printf("%s is scanning files...\n", players[i].name);
        sleep(1); // Simulate scanning delay per player
    }

    // Open the current directory
    if ((dir = opendir(".")) != NULL) {
        while ((entry = readdir(dir)) != NULL) {
            for (int i = 0; i < db->num_signatures; i++) {
                if (strstr(entry->d_name, db->virus_signatures[i]) != NULL) {
                    printf("Warning: Potential virus detected in file: %s (Signature: %s)\n", entry->d_name, db->virus_signatures[i]);
                    foundVires++;
                }
            }
        }
        closedir(dir);
    } else {
        perror("Unable to open directory");
    }

    if (foundVires == 0) {
        printf("No threats found by any players.\n");
    }
}

int main() {
    Player players[MAX_PLAYERS];
    VirusDatabase virusDatabase;
    int playerCount;

    initVirusDatabase(&virusDatabase);

    printf("Welcome to the Multiplayer Antivirus Scanner!\n");
    printf("Enter the number of players (1 - %d): ", MAX_PLAYERS);
    scanf("%d", &playerCount);

    if (playerCount < 1 || playerCount > MAX_PLAYERS) {
        printf("Invalid number of players. Exiting...\n");
        return 1;
    }

    // Get players' names
    for (int i = 0; i < playerCount; i++) {
        printf("Enter name for player %d: ", i + 1);
        scanf("%s", players[i].name);
    }

    startScan(players, playerCount, &virusDatabase);
    printf("Scan complete!\n");

    return 0;
}