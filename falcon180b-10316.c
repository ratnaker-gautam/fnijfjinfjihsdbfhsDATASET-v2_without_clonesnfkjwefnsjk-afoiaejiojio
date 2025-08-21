//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100
#define MAX_GENRES 50

struct Song {
    char title[100];
    char artist[50];
    char album[100];
    char genre[20];
};

struct Artist {
    char name[50];
    int numSongs;
};

struct Album {
    char title[100];
    int numSongs;
};

struct Genre {
    char name[20];
    int numSongs;
};

void addSong(struct Song *songs, int numSongs) {
    printf("Enter song title: ");
    scanf("%s", songs[numSongs].title);
    printf("Enter artist name: ");
    scanf("%s", songs[numSongs].artist);
    printf("Enter album title: ");
    scanf("%s", songs[numSongs].album);
    printf("Enter genre: ");
    scanf("%s", songs[numSongs].genre);
    numSongs++;
}

void displaySongs(struct Song *songs, int numSongs) {
    for (int i = 0; i < numSongs; i++) {
        printf("%d. %s - %s (%s)\n", i+1, songs[i].title, songs[i].artist, songs[i].genre);
    }
}

void addArtist(struct Artist *artists, int numArtists, char *artistName) {
    strcpy(artists[numArtists].name, artistName);
    artists[numArtists].numSongs = 0;
    numArtists++;
}

void displayArtists(struct Artist *artists, int numArtists) {
    for (int i = 0; i < numArtists; i++) {
        printf("%s (%d songs)\n", artists[i].name, artists[i].numSongs);
    }
}

void addAlbum(struct Album *albums, int numAlbums, char *albumTitle) {
    strcpy(albums[numAlbums].title, albumTitle);
    albums[numAlbums].numSongs = 0;
    numAlbums++;
}

void displayAlbums(struct Album *albums, int numAlbums) {
    for (int i = 0; i < numAlbums; i++) {
        printf("%s (%d songs)\n", albums[i].title, albums[i].numSongs);
    }
}

void addGenre(struct Genre *genres, int numGenres, char *genreName) {
    strcpy(genres[numGenres].name, genreName);
    genres[numGenres].numSongs = 0;
    numGenres++;
}

void displayGenres(struct Genre *genres, int numGenres) {
    for (int i = 0; i < numGenres; i++) {
        printf("%s (%d songs)\n", genres[i].name, genres[i].numSongs);
    }
}

int main() {
    struct Song songs[MAX_SONGS];
    int numSongs = 0;
    char choice;

    while (1) {
        printf("1. Add song\n2. Display songs\n3. Add artist\n4. Display artists\n5. Add album\n6. Display albums\n7. Add genre\n8. Display genres\n9. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                addSong(songs, numSongs);
                break;
            case '2':
                displaySongs(songs, numSongs);
                break;
            case '3':
                char artistName[50];
                printf("Enter artist name: ");
                scanf("%s", artistName);
                addArtist(songs, numSongs, artistName);
                break;
            case '4':
                displayArtists(songs, numSongs);
                break;
            case '5':
                char albumTitle[100];
                printf("Enter album title: ");
                scanf("%s", albumTitle);
                addAlbum(songs, numSongs, albumTitle);
                break;
            case '6':
                displayAlbums(songs, numSongs);
                break;
            case '7':
                char genreName[20];
                printf("Enter genre: ");
                scanf("%s", genreName);
                addGenre(songs, numSongs, genreName);
                break;
            case '8':
                displayGenres(songs, numSongs);
                break;
            case '9':
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}