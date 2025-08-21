//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    int duration; // in seconds
} Song;

typedef struct {
    Song songs[MAX_MUSIC];
    int count;
} MusicLibrary;

void initializeLibrary(MusicLibrary *library) {
    library->count = 0;
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_MUSIC) {
        printf("Library is full! Can't add more songs.\n");
        return;
    }
    
    Song newSong;

    printf("Enter song title: ");
    getchar(); // consume the newline character to avoid skipping input
    fgets(newSong.title, TITLE_LENGTH, stdin);
    newSong.title[strcspn(newSong.title, "\n")] = '\0'; // remove the newline
    
    printf("Enter artist name: ");
    fgets(newSong.artist, ARTIST_LENGTH, stdin);
    newSong.artist[strcspn(newSong.artist, "\n")] = '\0'; // remove the newline

    printf("Enter song duration (in seconds): ");
    scanf("%d", &newSong.duration);

    library->songs[library->count] = newSong;
    library->count++;

    printf("Song added!\n");
}

void displaySongs(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs in the library.\n");
        return;
    }

    printf("\n--- Music Library ---\n");
    for (int i = 0; i < library->count; i++) {
        printf("Song %d:\n", i + 1);
        printf("Title: %s\n", library->songs[i].title);
        printf("Artist: %s\n", library->songs[i].artist);
        printf("Duration: %d seconds\n\n", library->songs[i].duration);
    }
}

void deleteSong(MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs to delete.\n");
        return;
    }

    displaySongs(library);
    int index;
    printf("Enter the number of the song to delete: ");
    scanf("%d", &index);
    if (index < 1 || index > library->count) {
        printf("Invalid song number!\n");
        return;
    }

    for (int i = index - 1; i < library->count - 1; i++) {
        library->songs[i] = library->songs[i + 1];
    }
    library->count--;
    printf("Song deleted!\n");
}

void saveLibrary(const MusicLibrary *library, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }

    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s\n%s\n%d\n", library->songs[i].title,
                library->songs[i].artist, library->songs[i].duration);
    }
    fclose(file);
    printf("Library saved to %s.\n", filename);
}

void loadLibrary(MusicLibrary *library, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No saved library found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^\n]\n%99[^\n]\n%d\n", library->songs[library->count].title,
           library->songs[library->count].artist, &library->songs[library->count].duration) == 3) {
        library->count++;
        if (library->count >= MAX_MUSIC) {
            printf("Library reached maximum capacity!\n");
            break;
        }
    }
    fclose(file);
    printf("Library loaded. %d songs found.\n", library->count);
}

int main() {
    MusicLibrary myLibrary;
    initializeLibrary(&myLibrary);
    
    loadLibrary(&myLibrary, "music_library.txt");

    int choice;

    do {
        printf("\n--- Music Library Management System ---\n");
        printf("1. Add Song\n");
        printf("2. Display Songs\n");
        printf("3. Delete Song\n");
        printf("4. Save Library\n");
        printf("5. Load Library\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addSong(&myLibrary); break;
            case 2: displaySongs(&myLibrary); break;
            case 3: deleteSong(&myLibrary); break;
            case 4: saveLibrary(&myLibrary, "music_library.txt"); break;
            case 5: loadLibrary(&myLibrary, "music_library.txt"); break;
            case 6: printf("Exiting the program. Goodbye!\n"); break;
            default: printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 6);

    return 0;
}