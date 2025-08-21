//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LEN 50
#define MAX_ARTIST_LEN 50
#define MAX_ALBUM_LEN 100
#define MAX_GENRE_LEN 20
#define MAX_YEAR_LEN 4
#define MAX_TRACK_NUM 3
#define MAX_TRACKS 100

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    char genre[MAX_GENRE_LEN];
    char year[MAX_YEAR_LEN];
    int track_num;
} Track;

typedef struct {
    int num_tracks;
    Track tracks[MAX_TRACKS];
} Album;

typedef struct {
    int num_albums;
    Album albums[MAX_TRACKS];
} MusicLibrary;

void init_music_library(MusicLibrary *ml) {
    ml->num_albums = 0;
}

void add_album(MusicLibrary *ml, Album *album) {
    if (ml->num_albums >= MAX_TRACKS) {
        printf("Error: Maximum number of albums reached.\n");
        return;
    }
    ml->albums[ml->num_albums] = *album;
    ml->num_albums++;
}

void print_album(Album *album) {
    printf("Album: %s\n", album->tracks[0].title);
    printf("Artist: %s\n", album->tracks[0].artist);
    printf("Year: %s\n", album->tracks[0].year);
    printf("Genre: %s\n", album->tracks[0].genre);
    printf("Track number: %d\n", album->tracks[0].track_num);
}

void print_music_library(MusicLibrary *ml) {
    int i;
    for (i = 0; i < ml->num_albums; i++) {
        print_album(&ml->albums[i]);
    }
}

int main() {
    MusicLibrary ml;
    init_music_library(&ml);
    add_album(&ml, &(Album){
       .num_tracks = 1,
       .tracks = {
            {
               .title = "My Heart Will Go On",
               .artist = "Celine Dion",
               .album = "Titanic Soundtrack",
               .genre = "Pop",
               .year = "1997",
               .track_num = 1,
            },
        },
    });
    print_music_library(&ml);
    return 0;
}