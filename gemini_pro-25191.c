//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
};

struct artist {
    char name[50];
    char genre[50];
    int num_songs;
    struct song *songs;
};

struct album {
    char title[50];
    char artist[50];
    int year;
    int num_songs;
    struct song *songs;
};

struct library {
    struct song songs[MAX_SONGS];
    struct artist artists[MAX_ARTISTS];
    struct album albums[MAX_ALBUMS];
    int num_songs;
    int num_artists;
    int num_albums;
};

void add_song(struct library *library, struct song *song) {
    library->songs[library->num_songs++] = *song;
}

void add_artist(struct library *library, struct artist *artist) {
    library->artists[library->num_artists++] = *artist;
}

void add_album(struct library *library, struct album *album) {
    library->albums[library->num_albums++] = *album;
}

void print_library(struct library *library) {
    printf("Songs:\n");
    for (int i = 0; i < library->num_songs; i++) {
        printf("%s - %s - %s (%d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].album, library->songs[i].year);
    }

    printf("\nArtists:\n");
    for (int i = 0; i < library->num_artists; i++) {
        printf("%s - %s (%d songs)\n", library->artists[i].name, library->artists[i].genre, library->artists[i].num_songs);
    }

    printf("\nAlbums:\n");
    for (int i = 0; i < library->num_albums; i++) {
        printf("%s - %s (%d) - %d songs\n", library->albums[i].title, library->albums[i].artist, library->albums[i].year, library->albums[i].num_songs);
    }
}

int main() {
    struct library library;
    library.num_songs = 0;
    library.num_artists = 0;
    library.num_albums = 0;

    struct song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1};
    add_song(&library, &song1);

    struct song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1};
    add_song(&library, &song2);

    struct song song3 = {"Smells Like Teen Spirit", "Nirvana", "Nevermind", 1991, 1};
    add_song(&library, &song3);

    struct artist artist1 = {"Queen", "Rock", 2, &song1};
    add_artist(&library, &artist1);

    struct artist artist2 = {"Led Zeppelin", "Rock", 1, &song2};
    add_artist(&library, &artist2);

    struct artist artist3 = {"Nirvana", "Grunge", 1, &song3};
    add_artist(&library, &artist3);

    struct album album1 = {"A Night at the Opera", "Queen", 1975, 2, &song1};
    add_album(&library, &album1);

    struct album album2 = {"Led Zeppelin IV", "Led Zeppelin", 1971, 1, &song2};
    add_album(&library, &album2);

    struct album album3 = {"Nevermind", "Nirvana", 1991, 1, &song3};
    add_album(&library, &album3);

    print_library(&library);

    return 0;
}