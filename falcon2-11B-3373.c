//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SONGS 100
#define MAX_TITLE_LEN 50
#define MAX_ARTIST_LEN 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    int length;
} Song;

Song songs[MAX_SONGS];
int num_songs = 0;

void add_song(const char *title, const char *artist) {
    if (num_songs >= MAX_SONGS) {
        printf("Library is full.\n");
        return;
    }

    Song new_song = {title, artist, 0};
    songs[num_songs] = new_song;
    num_songs++;
}

void search_song(const char *title, const char *artist) {
    int i;

    for (i = 0; i < num_songs; i++) {
        if (strcmp(songs[i].title, title) == 0 || strcmp(songs[i].artist, artist) == 0) {
            printf("Song found at index %d:\n", i);
            printf("Title: %s\n", songs[i].title);
            printf("Artist: %s\n", songs[i].artist);
            printf("Length: %d\n", songs[i].length);
            break;
        }
    }

    if (i == num_songs) {
        printf("Song not found.\n");
    }
}

void display_library() {
    int i;

    printf("Library contents:\n");
    for (i = 0; i < num_songs; i++) {
        printf("Song %d:\n", i);
        printf("Title: %s\n", songs[i].title);
        printf("Artist: %s\n", songs[i].artist);
        printf("Length: %d\n", songs[i].length);
    }
}

int main() {
    add_song("Bohemian Rhapsody", "Queen");
    add_song("Hotel California", "Eagles");
    add_song("Imagine", "John Lennon");
    add_song("Sweet Child o' Mine", "Guns N' Roses");
    add_song("Stairway to Heaven", "Led Zeppelin");
    add_song("Livin' on a Prayer", "Bon Jovi");

    search_song("Bohemian Rhapsody", "Queen");
    search_song("Hotel California", "Eagles");
    search_song("Hotel California", "Queen");
    search_song("Imagine", "John Lennon");
    search_song("Imagine", "Queen");
    search_song("Livin' on a Prayer", "Bon Jovi");
    search_song("Stairway to Heaven", "Queen");

    display_library();

    return 0;
}