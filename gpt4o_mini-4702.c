//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_LIB 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    int year;
    char genre[30];
} MusicTrack;

typedef struct {
    MusicTrack tracks[MAX_MUSIC_LIB];
    int trackCount;
} MusicLibrary;

void initializeLibrary(MusicLibrary *library) {
    library->trackCount = 0;
}

void addTrack(MusicLibrary *library) {
    if (library->trackCount >= MAX_MUSIC_LIB) {
        printf("Music library is full, cannot add more tracks.\n");
        return;
    }
    
    printf("Enter track title: ");
    fgets(library->tracks[library->trackCount].title, TITLE_LENGTH, stdin);
    library->tracks[library->trackCount].title[strcspn(library->tracks[library->trackCount].title, "\n")] = 0; // Remove newline
    
    printf("Enter artist name: ");
    fgets(library->tracks[library->trackCount].artist, ARTIST_LENGTH, stdin);
    library->tracks[library->trackCount].artist[strcspn(library->tracks[library->trackCount].artist, "\n")] = 0; // Remove newline
    
    printf("Enter release year: ");
    scanf("%d", &library->tracks[library->trackCount].year);
    getchar();  // Clear newline from input buffer
    
    printf("Enter genre: ");
    fgets(library->tracks[library->trackCount].genre, 30, stdin);
    library->tracks[library->trackCount].genre[strcspn(library->tracks[library->trackCount].genre, "\n")] = 0; // Remove newline
    
    library->trackCount++;
    printf("Track added successfully.\n");
}

void displayLibrary(MusicLibrary *library) {
    if (library->trackCount == 0) {
        printf("No tracks in the library.\n");
        return;
    }
    
    printf("\nMusic Library:\n");
    for (int i = 0; i < library->trackCount; i++) {
        printf("Track %d:\n", i + 1);
        printf("Title: %s\n", library->tracks[i].title);
        printf("Artist: %s\n", library->tracks[i].artist);
        printf("Year: %d\n", library->tracks[i].year);
        printf("Genre: %s\n\n", library->tracks[i].genre);
    }
}

void deleteTrack(MusicLibrary *library) {
    if (library->trackCount == 0) {
        printf("No tracks to delete.\n");
        return;
    }
    
    displayLibrary(library);
    
    int trackIndex;
    printf("Enter the track number to delete: ");
    scanf("%d", &trackIndex);
    getchar();  // Clear newline from input buffer
    
    if (trackIndex < 1 || trackIndex > library->trackCount) {
        printf("Invalid track number.\n");
        return;
    }
    
    for (int i = trackIndex - 1; i < library->trackCount - 1; i++) {
        library->tracks[i] = library->tracks[i + 1];
    }
    
    library->trackCount--;
    printf("Track deleted successfully.\n");
}

void searchTrack(MusicLibrary *library) {
    if (library->trackCount == 0) {
        printf("No tracks available to search.\n");
        return;
    }
    
    char searchTitle[TITLE_LENGTH];
    printf("Enter the title of the track to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline
    
    int found = 0;
    for (int i = 0; i < library->trackCount; i++) {
        if (strcasecmp(library->tracks[i].title, searchTitle) == 0) {
            printf("Track found:\n");
            printf("Title: %s\n", library->tracks[i].title);
            printf("Artist: %s\n", library->tracks[i].artist);
            printf("Year: %d\n", library->tracks[i].year);
            printf("Genre: %s\n\n", library->tracks[i].genre);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Track not found in the library.\n");
    }
}

void menu() {
    printf("\nMusic Library Management System\n");
    printf("1. Add Track\n");
    printf("2. Display Library\n");
    printf("3. Delete Track\n");
    printf("4. Search Track\n");
    printf("5. Exit\n");
}

int main() {
    MusicLibrary myMusicLibrary;
    initializeLibrary(&myMusicLibrary);
    
    int choice;
    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear the newline from the input buffer
        
        switch (choice) {
            case 1:
                addTrack(&myMusicLibrary);
                break;
            case 2:
                displayLibrary(&myMusicLibrary);
                break;
            case 3:
                deleteTrack(&myMusicLibrary);
                break;
            case 4:
                searchTrack(&myMusicLibrary);
                break;
            case 5:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}