//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRACK_LENGTH 100
#define MAX_ARTIST_LENGTH 50
#define MAX_ALBUM_LENGTH 100
#define MAX_PLAYLIST_LENGTH 20
#define MAX_PLAYLIST_TRACKS 100

typedef struct {
    char title[MAX_TRACK_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    int length;
} Track;

typedef struct {
    char name[MAX_PLAYLIST_LENGTH];
    int num_tracks;
    Track tracks[MAX_PLAYLIST_TRACKS];
} Playlist;

void print_track(Track track) {
    printf("Title: %s\n", track.title);
    printf("Artist: %s\n", track.artist);
    printf("Album: %s\n", track.album);
    printf("Length: %d seconds\n\n", track.length);
}

void print_playlist(Playlist playlist) {
    printf("Playlist: %s\n", playlist.name);
    printf("Number of tracks: %d\n", playlist.num_tracks);
    for (int i = 0; i < playlist.num_tracks; i++) {
        print_track(playlist.tracks[i]);
    }
}

int main() {
    // Create some sample tracks
    Track track1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 183};
    Track track2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 282};
    Track track3 = {"November Rain", "Guns N' Roses", "Use Your Illusion I", 420};

    // Create a playlist and add the tracks
    Playlist playlist1 = {"Classic Rock", 3, {track1, track2, track3}};

    // Print the playlist
    print_playlist(playlist1);

    return 0;
}