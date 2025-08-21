//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Album {
    char title[50];
    char artist[50];
    int year;
    int numTracks;
    int trackLengths[100];
};

struct MusicLibrary {
    struct Album albums[100];
    int numAlbums;
};

int main() {
    struct MusicLibrary library;

    library.numAlbums = 0;

    int choice;
    int trackIndex;

    while (1) {
        printf("1. Add album\n");
        printf("2. Remove album\n");
        printf("3. List albums\n");
        printf("4. Update album\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter album title: ");
                fgets(library.albums[library.numAlbums].title, sizeof(library.albums[library.numAlbums].title), stdin);
                printf("Enter album artist: ");
                fgets(library.albums[library.numAlbums].artist, sizeof(library.albums[library.numAlbums].artist), stdin);
                printf("Enter album year: ");
                scanf("%d", &library.albums[library.numAlbums].year);
                printf("Enter album track lengths (separated by spaces): ");
                fgets(library.albums[library.numAlbums].trackLengths, sizeof(library.albums[library.numAlbums].trackLengths), stdin);
                library.albums[library.numAlbums].numTracks = (int)strlen(library.albums[library.numAlbums].trackLengths);
                library.numAlbums++;
                break;
            case 2:
                printf("Enter album index to remove: ");
                scanf("%d", &trackIndex);
                if (trackIndex < library.numAlbums) {
                    for (int i = trackIndex; i < library.numAlbums - 1; i++) {
                        library.albums[i] = library.albums[i + 1];
                    }
                    library.numAlbums--;
                    break;
                }
                printf("Invalid album index.\n");
                break;
            case 3:
                printf("Albums: \n");
                for (int i = 0; i < library.numAlbums; i++) {
                    printf("Album %d:\n", i + 1);
                    printf("Title: %s\n", library.albums[i].title);
                    printf("Artist: %s\n", library.albums[i].artist);
                    printf("Year: %d\n", library.albums[i].year);
                    printf("Tracks: %d\n", library.albums[i].numTracks);
                    printf("Track lengths: ");
                    for (int j = 0; j < library.albums[i].numTracks; j++) {
                        printf("%d ", library.albums[i].trackLengths[j]);
                    }
                    printf("\n");
                }
                break;
            case 4:
                printf("Enter album index to update: ");
                scanf("%d", &trackIndex);
                if (trackIndex < library.numAlbums) {
                    printf("Enter new album title: ");
                    fgets(library.albums[trackIndex].title, sizeof(library.albums[trackIndex].title), stdin);
                    printf("Enter new album artist: ");
                    fgets(library.albums[trackIndex].artist, sizeof(library.albums[trackIndex].artist), stdin);
                    printf("Enter new album year: ");
                    scanf("%d", &library.albums[trackIndex].year);
                    printf("Enter new album track lengths (separated by spaces): ");
                    fgets(library.albums[trackIndex].trackLengths, sizeof(library.albums[trackIndex].trackLengths), stdin);
                    library.albums[trackIndex].numTracks = (int)strlen(library.albums[trackIndex].trackLengths);
                    break;
                }
                printf("Invalid album index.\n");
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}