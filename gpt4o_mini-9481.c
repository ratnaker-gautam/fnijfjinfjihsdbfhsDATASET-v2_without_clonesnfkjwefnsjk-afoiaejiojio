//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 100
#define MAX_TITLE 100
#define MAX_ARTIST 100
#define DATABASE_FILE "music_library.txt"

typedef struct {
    char title[MAX_TITLE];
    char artist[MAX_ARTIST];
} Track;

void addTrack();
void displayTracks();
void searchTrack();
void loadTracks(Track tracks[], int *count);
void saveTracks(Track tracks[], int count);

int main() {
    int choice;

    while (1) {
        printf("\nMusic Library Management System\n");
        printf("1. Add Track\n");
        printf("2. Display Tracks\n");
        printf("3. Search Track\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTrack();
                break;
            case 2:
                displayTracks();
                break;
            case 3:
                searchTrack();
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void addTrack() {
    Track newTrack;
    FILE *file = fopen(DATABASE_FILE, "a");
    if (file == NULL) {
        printf("Could not open file to add track.\n");
        return;
    }

    printf("Enter track title: ");
    getchar(); // Clear newline from buffer
    fgets(newTrack.title, MAX_TITLE, stdin);
    strtok(newTrack.title, "\n"); // Remove trailing newline

    printf("Enter artist name: ");
    fgets(newTrack.artist, MAX_ARTIST, stdin);
    strtok(newTrack.artist, "\n"); // Remove trailing newline

    fprintf(file, "%s,%s\n", newTrack.title, newTrack.artist);
    fclose(file);
    printf("Track added successfully!\n");
}

void displayTracks() {
    Track tracks[MAX_TRACKS];
    int count = 0;
    loadTracks(tracks, &count);

    printf("\nMusic Tracks:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Title: %s, Artist: %s\n", i + 1, tracks[i].title, tracks[i].artist);
    }
}

void searchTrack() {
    Track tracks[MAX_TRACKS];
    int count = 0;
    loadTracks(tracks, &count);

    char query[MAX_TITLE];
    printf("Enter track title to search: ");
    getchar(); // Clear newline from buffer
    fgets(query, MAX_TITLE, stdin);
    strtok(query, "\n"); // Remove trailing newline

    printf("Search Results:\n");
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(tracks[i].title, query) != NULL) {
            printf("Title: %s, Artist: %s\n", tracks[i].title, tracks[i].artist);
            found = 1;
        }
    }
    if (!found) {
        printf("No tracks found with the given title.\n");
    }
}

void loadTracks(Track tracks[], int *count) {
    FILE *file = fopen(DATABASE_FILE, "r");
    if (file == NULL) {
        *count = 0;
        return;
    }

    while (fscanf(file, "%99[^,],%99[^\n]\n", tracks[*count].title, tracks[*count].artist) != EOF) {
        (*count)++;
    }
    fclose(file);
}

void saveTracks(Track tracks[], int count) {
    FILE *file = fopen(DATABASE_FILE, "w");
    if (file != NULL) {
        for (int i = 0; i < count; i++) {
            fprintf(file, "%s,%s\n", tracks[i].title, tracks[i].artist);
        }
        fclose(file);
    }
}