//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LEN 50
#define ARTIST_LEN 50
#define GENRE_LEN 30

typedef struct {
    char title[TITLE_LEN];
    char artist[ARTIST_LEN];
    char genre[GENRE_LEN];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

void addSong(MusicLibrary *library);
void displaySongs(const MusicLibrary *library);
void searchByGenre(const MusicLibrary *library, const char *genre);
void welcomeMessage();

int main() {
    MusicLibrary library = { .count = 0 };
    int choice;

    welcomeMessage();

    while (1) {
        printf("\n1. Add a Song\n2. Display All Songs\n3. Search by Genre\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline

        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                displaySongs(&library);
                break;
            case 3:
                {
                    char genre[GENRE_LEN];
                    printf("Enter genre to search: ");
                    fgets(genre, GENRE_LEN, stdin);
                    genre[strcspn(genre, "\n")] = 0; // Remove newline
                    searchByGenre(&library, genre);
                }
                break;
            case 4:
                printf("Farewell! Until next song beckons...\n");
                exit(0);
            default:
                printf("Alas! Please choose a valid option.\n");
        }
    }
    return 0;
}

void welcomeMessage() {
    printf("Welcome to the Music Library, where melodies clash and hearts entwine!\n");
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_SONGS) {
        printf("The library is full! Unable to add more songs.\n");
        return;
    }

    printf("Enter song title: ");
    fgets(library->songs[library->count].title, TITLE_LEN, stdin);
    library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = 0; // Remove newline

    printf("Enter song artist: ");
    fgets(library->songs[library->count].artist, ARTIST_LEN, stdin);
    library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = 0; // Remove newline

    printf("Enter song genre: ");
    fgets(library->songs[library->count].genre, GENRE_LEN, stdin);
    library->songs[library->count].genre[strcspn(library->songs[library->count].genre, "\n")] = 0; // Remove newline

    library->count++;
    printf("A new song was added to the library, like a sonnet of love.\n");
}

void displaySongs(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("Oh no! The library holds no songs yet!\n");
        return;
    }

    printf("\nSongs in the Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Title: %s, Artist: %s, Genre: %s\n", library->songs[i].title, library->songs[i].artist, library->songs[i].genre);
    }
}

void searchByGenre(const MusicLibrary *library, const char *genre) {
    int found = 0;
    
    printf("\nSearching for songs in the genre of '%s'...\n", genre);
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->songs[i].genre, genre) == 0) {
            printf("Found - Title: %s, Artist: %s\n", library->songs[i].title, library->songs[i].artist);
            found = 1;
        }
    }

    if (!found) {
        printf("No songs found in this tragic genre...\n");
    }
}