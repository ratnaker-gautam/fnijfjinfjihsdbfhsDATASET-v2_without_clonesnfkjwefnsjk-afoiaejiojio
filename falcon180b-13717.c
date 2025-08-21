//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_SONG_LENGTH 1000
#define MAX_PLAYLISTS 100
#define MAX_PLAYLIST_LENGTH 100

typedef struct {
    char title[MAX_SONG_LENGTH];
    char artist[MAX_SONG_LENGTH];
    char album[MAX_SONG_LENGTH];
    int length;
    int id;
} Song;

typedef struct {
    char name[MAX_PLAYLIST_LENGTH];
    int num_songs;
    int songs[MAX_PLAYLIST_LENGTH];
} Playlist;

int num_songs = 0;
int num_playlists = 0;

Song songs[MAX_SONGS];
Playlist playlists[MAX_PLAYLISTS];

void add_song(char* title, char* artist, char* album, int length) {
    Song* new_song = &songs[num_songs];
    strcpy(new_song->title, title);
    strcpy(new_song->artist, artist);
    strcpy(new_song->album, album);
    new_song->length = length;
    new_song->id = num_songs;
    num_songs++;
}

void add_playlist(char* name) {
    Playlist* new_playlist = &playlists[num_playlists];
    strcpy(new_playlist->name, name);
    new_playlist->num_songs = 0;
    num_playlists++;
}

void add_song_to_playlist(int playlist_id, int song_id) {
    Playlist* playlist = &playlists[playlist_id];
    playlist->songs[playlist->num_songs] = song_id;
    playlist->num_songs++;
}

void print_song(Song* song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
    printf("Length: %d seconds\n", song->length);
    printf("ID: %d\n", song->id);
}

void print_playlist(Playlist* playlist) {
    printf("Playlist: %s\n", playlist->name);
    printf("Number of songs: %d\n", playlist->num_songs);
    for (int i = 0; i < playlist->num_songs; i++) {
        Song* song = &songs[playlist->songs[i]];
        print_song(song);
    }
}

int main() {
    add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 240);
    add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 500);
    add_song("Smells Like Teen Spirit", "Nirvana", "Nevermind", 300);
    add_playlist("Rock Classics");
    add_song_to_playlist(0, 0);
    add_song_to_playlist(0, 1);
    add_song_to_playlist(0, 2);
    print_playlist(&playlists[0]);

    return 0;
}