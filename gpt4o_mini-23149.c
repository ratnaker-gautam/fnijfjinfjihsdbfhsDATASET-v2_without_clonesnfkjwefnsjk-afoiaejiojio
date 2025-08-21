//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 256
#define RECOVERY_ATTEMPTS 3

typedef struct {
    char name[FILE_NAME_LENGTH];
    int is_recovered;
} File;

void display_files(File files[], int count) {
    printf("\n=== File Recovery System ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, files[i].name, files[i].is_recovered ? "Recovered" : "Not Recovered");
    }
}

int attempt_recovery(File *file) {
    printf("Attempting to recover %s...\n", file->name);
    for (int attempt = 1; attempt <= RECOVERY_ATTEMPTS; attempt++) {
        printf("Recovery attempt #%d in progress...\n", attempt);
        int success = rand() % 2;  // Randomly decides if recovery is successful
        if (success) {
            file->is_recovered = 1;
            printf("Success! %s has been recovered! 🎉\n", file->name);
            return 1;
        } else {
            printf("Oops! Failed to recover %s. Tried to bribe it with chocolate! 🍫\n", file->name);
            sleep(1);  // Wait for a second before the next attempt
        }
    }
    printf("Despair! All recovery attempts for %s have failed. 😢\n", file->name);
    return 0;
}

void simulate_file_loss(File files[], int count) {
    for (int i = 0; i < count; i++) {
        if (rand() % 100 < 50) {  // Randomly choose files that are lost
            files[i].is_recovered = 0;  // It was there, now it's gone!
            printf("Oh no! %s has been lost! 🔥🔥\n", files[i].name);
        } else {
            files[i].is_recovered = 1;  // Some files just want to stay!
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    int file_count = 5;
    File files[MAX_FILES] = {
        {"document.txt", 1},
        {"photo.png", 1},
        {"presentation.ppt", 1},
        {"notes.md", 1},
        {"doodles.bmp", 1}
    };

    // Simulating the tragic event of losing some files
    simulate_file_loss(files, file_count);

    display_files(files, file_count);

    for (int i = 0; i < file_count; i++) {
        if (!files[i].is_recovered) {
            attempt_recovery(&files[i]);
        }
    }

    printf("\n=== Recovery Summary ===\n");
    display_files(files, file_count);

    printf("\nAll done! If a file is still missing, just pretend it was never there. 😎 Bye!\n");
    return 0;
}