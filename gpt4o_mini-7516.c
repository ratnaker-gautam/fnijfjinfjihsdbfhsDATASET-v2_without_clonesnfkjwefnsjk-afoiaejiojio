//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 50
#define ARTIST_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

// Prototypes
void addSong(MusicLibrary *library);
void displaySongs(const MusicLibrary *library);
void findSong(const MusicLibrary *library);
void deleteSong(MusicLibrary *library);
void clearScreen();

int main() {
    MusicLibrary library = {{0}, 0};
    int choice;

    printf("🎤 Welcome to the GiggleTunes Music Library! 🎶\n");

    while (1) {
        printf("\nChoose an action:\n");
        printf("1. Add a song\n");
        printf("2. Display all songs\n");
        printf("3. Find a song\n");
        printf("4. Delete a song\n");
        printf("5. Exit the Funk Train\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        clearScreen();

        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                displaySongs(&library);
                break;
            case 3:
                findSong(&library);
                break;
            case 4:
                deleteSong(&library);
                break;
            case 5:
                printf("🚪 Exiting the Funk Train. Keep on groovin'! 🎤\n");
                return 0;
            default:
                printf("🤔 Uh-oh! That doesn't look like a valid choice!\n");
        }
    }

    return 0;
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_SONGS) {
        printf("😱 Oops! Can't add more songs, we're out of space on the disco floor!\n");
        return;
    }
    printf("🎵 Add your fabulous song details\n");
    printf("Enter the title: ");
    getchar(); // to clear the newline left by previous input
    fgets(library->songs[library->count].title, TITLE_LENGTH, stdin);
    strtok(library->songs[library->count].title, "\n"); // Remove newline

    printf("Enter the artist: ");
    fgets(library->songs[library->count].artist, ARTIST_LENGTH, stdin);
    strtok(library->songs[library->count].artist, "\n"); // Remove newline

    library->count++;
    printf("🎉 You've added '%s' by '%s' to the library. Keep jamming! 🎸\n",
           library->songs[library->count - 1].title,
           library->songs[library->count - 1].artist);
}

void displaySongs(const MusicLibrary *library) {
    printf("\n🎶 Here's the list of songs in your library:\n");
    if (library->count == 0) {
        printf("😴 Your library is empty! Add some songs to wake it up!\n");
        return;
    }
    for (int i = 0; i < library->count; i++) {
        printf("%d. '%s' by '%s'\n", i + 1,
               library->songs[i].title,
               library->songs[i].artist);
    }
}

void findSong(const MusicLibrary *library) {
    char searchTitle[TITLE_LENGTH];
    printf("🔍 Enter the title of the song you're looking for: ");
    getchar();
    fgets(searchTitle, TITLE_LENGTH, stdin);
    strtok(searchTitle, "\n"); // Remove newline

    printf("Searching for '%s'...\n", searchTitle);
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->songs[i].title, searchTitle) == 0) {
            printf("🎧 Found it! '%s' by '%s'\n", library->songs[i].title, library->songs[i].artist);
            return;
        }
    }
    printf("😞 Sorry, we couldn't find '%s'. Maybe it went on a vacation?\n", searchTitle);
}

void deleteSong(MusicLibrary *library) {
    int index;
    printf("🗑️ Which song would you like to delete? Enter the number: ");
    scanf("%d", &index);
    index--; // To match array index

    if (index < 0 || index >= library->count) {
        printf("🚫 Invalid number! Check your counting skills! 💁‍♂️\n");
        return;
    }

    printf("Deleting '%s' by '%s' from the library...\n",
           library->songs[index].title, library->songs[index].artist);

    for (int i = index; i < library->count - 1; i++) {
        library->songs[i] = library->songs[i + 1];
    }
    library->count--;

    printf("🎉 Song deleted! Our library is now one note lighter! 🎶\n");
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}