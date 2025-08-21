//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALBUMS 100
#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 100

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    int year;
} Album;

typedef struct {
    Album albums[MAX_ALBUMS];
    int count; 
} MusicLibrary;

// Function prototypes
void initializeLibrary(MusicLibrary* library);
void addAlbum(MusicLibrary* library, const char* title, const char* artist, int year);
void displayAlbums(const MusicLibrary* library);
void deleteAlbum(MusicLibrary* library, const char* title);
Album* searchAlbum(const MusicLibrary* library, const char* title);

int main() {
    MusicLibrary library;
    initializeLibrary(&library);

    int choice;
    char title[MAX_TITLE_LEN], artist[MAX_ARTIST_LEN];
    int year;

    do {
        printf("\n=== Music Library Management System ===\n");
        printf("1. Add Album\n");
        printf("2. Display Albums\n");
        printf("3. Delete Album\n");
        printf("4. Search Album\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume the newline character

        switch (choice) {
            case 1:
                printf("Enter album title: ");
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = '\0';  // Remove newline
                printf("Enter artist: ");
                fgets(artist, MAX_ARTIST_LEN, stdin);
                artist[strcspn(artist, "\n")] = '\0';  // Remove newline
                printf("Enter release year: ");
                scanf("%d", &year);
                addAlbum(&library, title, artist, year);
                break;

            case 2:
                displayAlbums(&library);
                break;

            case 3:
                printf("Enter album title to delete: ");
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = '\0';  // Remove newline
                deleteAlbum(&library, title);
                break;

            case 4:
                printf("Enter album title to search: ");
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = '\0';  // Remove newline
                Album* album = searchAlbum(&library, title);
                if (album) {
                    printf("Album found: %s by %s (%d)\n", album->title, album->artist, album->year);
                } else {
                    printf("Album not found.\n");
                }
                break;

            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;

            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

void initializeLibrary(MusicLibrary* library) {
    library->count = 0;
}

void addAlbum(MusicLibrary* library, const char* title, const char* artist, int year) {
    if (library->count < MAX_ALBUMS) {
        strcpy(library->albums[library->count].title, title);
        strcpy(library->albums[library->count].artist, artist);
        library->albums[library->count].year = year;
        library->count++;
        printf("Album added successfully!\n");
    } else {
        printf("Library is full! Cannot add more albums.\n");
    }
}

void displayAlbums(const MusicLibrary* library) {
    if (library->count == 0) {
        printf("No albums in the library.\n");
    } else {
        printf("\n=== Album List ===\n");
        for (int i = 0; i < library->count; i++) {
            printf("Title: %s | Artist: %s | Year: %d\n",
                   library->albums[i].title,
                   library->albums[i].artist,
                   library->albums[i].year);
        }
    }
}

void deleteAlbum(MusicLibrary* library, const char* title) {
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->albums[i].title, title) == 0) {
            // Shift all albums down
            for (int j = i; j < library->count - 1; j++) {
                library->albums[j] = library->albums[j + 1];
            }
            library->count--;
            printf("Album deleted successfully!\n");
            return;
        }
    }
    printf("Album not found. Cannot delete.\n");
}

Album* searchAlbum(const MusicLibrary* library, const char* title) {
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->albums[i].title, title) == 0) {
            return &library->albums[i];
        }
    }
    return NULL;
}