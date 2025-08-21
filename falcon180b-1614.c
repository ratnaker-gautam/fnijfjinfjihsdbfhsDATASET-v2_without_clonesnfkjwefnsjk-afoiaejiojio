//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define a struct for the music tracks
typedef struct {
    char title[100];
    char artist[100];
    int duration;
    int year;
    char genre[50];
} Track;

// Define a struct for the music albums
typedef struct {
    char title[100];
    int year;
    int num_tracks;
    Track tracks[100];
} Album;

// Function prototypes
void add_track(Album *album);
void display_album(Album *album);

int main() {
    Album library;
    strcpy(library.title, "My Music Library");
    library.year = 2021;
    library.num_tracks = 0;

    int choice;
    while(1) {
        printf("\nMusic Library Management System\n");
        printf("1. Add track\n2. Display album\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                add_track(&library);
                break;
            case 2:
                display_album(&library);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

void add_track(Album *album) {
    int i;
    for(i=0; i<album->num_tracks; i++) {
        if(strcmp(album->tracks[i].title, "") == 0) {
            printf("Enter details for track %d:\n", i+1);
            printf("Title: ");
            scanf("%s", album->tracks[i].title);
            printf("Artist: ");
            scanf("%s", album->tracks[i].artist);
            printf("Duration (in seconds): ");
            scanf("%d", &album->tracks[i].duration);
            printf("Year: ");
            scanf("%d", &album->tracks[i].year);
            printf("Genre: ");
            scanf("%s", album->tracks[i].genre);
            album->num_tracks++;
            return;
        }
    }
    printf("Album is full. Cannot add more tracks.\n");
}

void display_album(Album *album) {
    printf("\nAlbum details:\n");
    printf("Title: %s\n", album->title);
    printf("Year: %d\n", album->year);
    printf("Number of tracks: %d\n", album->num_tracks);

    int i;
    for(i=0; i<album->num_tracks; i++) {
        printf("\nTrack %d details:\n", i+1);
        printf("Title: %s\n", album->tracks[i].title);
        printf("Artist: %s\n", album->tracks[i].artist);
        printf("Duration (in seconds): %d\n", album->tracks[i].duration);
        printf("Year: %d\n", album->tracks[i].year);
        printf("Genre: %s\n\n", album->tracks[i].genre);
    }
}