//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 100
#define MAX_TITLE_LENGTH 50
#define MAX_ARTIST_LENGTH 50

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    int duration; // in seconds
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int track_count;
} MusicLibrary;

void initialize_library(MusicLibrary *library) {
    library->track_count = 0;
    printf("Music Library Initialized.\n");
}

void add_track(MusicLibrary *library, const char *title, const char *artist, int duration) {
    if (library->track_count >= MAX_TRACKS) {
        printf("Library is full! Cannot add more tracks.\n");
        return;
    }
    strcpy(library->tracks[library->track_count].title, title);
    strcpy(library->tracks[library->track_count].artist, artist);
    library->tracks[library->track_count].duration = duration;
    library->track_count++;
    printf("Added track: %s by %s (%d seconds)\n", title, artist, duration);
}

void view_tracks(const MusicLibrary *library) {
    if (library->track_count == 0) {
        printf("No tracks in the library.\n");
        return;
    }
    printf("Tracks in Library:\n");
    for (int i = 0; i < library->track_count; i++) {
        printf("%d: %s by %s [%d seconds]\n", i + 1, library->tracks[i].title,
               library->tracks[i].artist, library->tracks[i].duration);
    }
}

void delete_track(MusicLibrary *library, int index) {
    if (index < 1 || index > library->track_count) {
        printf("Invalid track number!\n");
        return;
    }
    for (int i = index - 1; i < library->track_count - 1; i++) {
        library->tracks[i] = library->tracks[i + 1];
    }
    library->track_count--;
    printf("Track deleted.\n");
}

void free_memory(MusicLibrary *library) {
    // No dynamic memory to free, but function for completeness
    printf("Exiting Music Library Management System.\n");
}

int main() {
    MusicLibrary library;
    initialize_library(&library);

    int choice;
    char title[MAX_TITLE_LENGTH], artist[MAX_ARTIST_LENGTH];
    int duration;

    do {
        printf("\nMusic Library Management System\n");
        printf("1. Add Track\n");
        printf("2. View Tracks\n");
        printf("3. Delete Track\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter track title: ");
                scanf(" %[^\n]", title);
                printf("Enter artist name: ");
                scanf(" %[^\n]", artist);
                printf("Enter duration (in seconds): ");
                scanf("%d", &duration);
                add_track(&library, title, artist, duration);
                break;
            case 2:
                view_tracks(&library);
                break;
            case 3:
                printf("Enter track number to delete: ");
                int track_number;
                scanf("%d", &track_number);
                delete_track(&library, track_number);
                break;
            case 4:
                free_memory(&library);
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}