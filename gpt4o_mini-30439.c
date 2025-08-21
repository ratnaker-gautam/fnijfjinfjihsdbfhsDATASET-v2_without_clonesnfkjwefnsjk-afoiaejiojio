//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100
#define FILENAME "music_library.txt"

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
} Song;

// Function Prototypes
void addSong();
void viewSongs();
void deleteSong();
void clearInputBuffer();
void saveToFile(Song songs[], int count);
int loadFromFile(Song songs[]);

int main() {
    int choice;

    while (1) {
        printf("\n======== Music Library Management System ========\n");
        printf("1. Add Song\n");
        printf("2. View Songs\n");
        printf("3. Delete Song\n");
        printf("4. Exit\n");
        printf("=================================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addSong();
                break;
            case 2:
                viewSongs();
                break;
            case 3:
                deleteSong();
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void addSong() {
    Song newSong;

    printf("Enter song title: ");
    fgets(newSong.title, TITLE_LENGTH, stdin);
    newSong.title[strcspn(newSong.title, "\n")] = 0;  // Remove newline character

    printf("Enter artist name: ");
    fgets(newSong.artist, ARTIST_LENGTH, stdin);
    newSong.artist[strcspn(newSong.artist, "\n")] = 0;  // Remove newline character

    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("Error opening file! Song not added.\n");
        return;
    }
    fprintf(file, "%s|%s\n", newSong.title, newSong.artist);
    fclose(file);
    printf("Song added successfully!\n");
}

void viewSongs() {
    Song songs[MAX_SONGS];
    int count = loadFromFile(songs);

    if (count == 0) {
        printf("No songs found in library.\n");
        return;
    }

    printf("\nCurrent Songs in Music Library:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Title: %s, Artist: %s\n", i + 1, songs[i].title, songs[i].artist);
    }
}

void deleteSong() {
    Song songs[MAX_SONGS];
    int count = loadFromFile(songs);

    if (count == 0) {
        printf("No songs found in library. Cannot delete.\n");
        return;
    }

    printf("\nChoose a song to delete:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Title: %s, Artist: %s\n", i + 1, songs[i].title, songs[i].artist);
    }

    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    clearInputBuffer();

    if (choice < 1 || choice > count) {
        printf("Invalid choice.\n");
        return;
    }

    FILE *file = fopen(FILENAME, "w");
    for (int i = 0; i < count; i++) {
        if (i != choice - 1) {  // Skip the song to delete
            fprintf(file, "%s|%s\n", songs[i].title, songs[i].artist);
        }
    }
    fclose(file);
    printf("Song deleted successfully!\n");
}

void clearInputBuffer() {
    while (getchar() != '\n');
}

void saveToFile(Song songs[], int count) {
    FILE *file = fopen(FILENAME, "w");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%s\n", songs[i].title, songs[i].artist);
    }
    fclose(file);
}

int loadFromFile(Song songs[]) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        return 0;  // No songs found
    }

    int count = 0;
    while (fscanf(file, "%99[^|]|%99[^\n]\n", songs[count].title, songs[count].artist) != EOF) {
        count++;
        if (count >= MAX_SONGS) {
            break;  // Prevent overflow
        }
    }
    fclose(file);
    return count;
}