//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    int duration;
} Song;

void addSong(Song* songs, int numSongs, char* title, char* artist, int duration) {
    if (numSongs >= MAX_SONGS) {
        printf("Error: Maximum number of songs reached.\n");
        return;
    }

    strncpy(songs[numSongs].title, title, MAX_TITLE_LENGTH);
    strncpy(songs[numSongs].artist, artist, MAX_ARTIST_LENGTH);
    songs[numSongs].duration = duration;

    numSongs++;
}

void printSongs(Song* songs, int numSongs) {
    printf("Songs:\n");
    for (int i = 0; i < numSongs; i++) {
        printf("Title: %s\n", songs[i].title);
        printf("Artist: %s\n", songs[i].artist);
        printf("Duration: %d seconds\n\n", songs[i].duration);
    }
}

void sortSongs(Song* songs, int numSongs, int (*compar)(const void*, const void*)) {
    qsort(songs, numSongs, sizeof(Song), compar);
}

int compareDuration(const void* a, const void* b) {
    Song* songA = (Song*)a;
    Song* songB = (Song*)b;

    if (songA->duration > songB->duration) {
        return 1;
    } else if (songA->duration < songB->duration) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    Song songs[MAX_SONGS];
    int numSongs = 0;

    addSong(songs, numSongs, "Bohemian Rhapsody", "Queen", 183);
    addSong(songs, numSongs, "Stairway to Heaven", "Led Zeppelin", 562);
    addSong(songs, numSongs, "November Rain", "Guns N' Roses", 525);
    addSong(songs, numSongs, "Don't Stop Believin'", "Journey", 246);
    addSong(songs, numSongs, "Hotel California", "Eagles", 365);

    printSongs(songs, numSongs);

    sortSongs(songs, numSongs, compareDuration);

    printf("Sorted by duration:\n");
    printSongs(songs, numSongs);

    return 0;
}