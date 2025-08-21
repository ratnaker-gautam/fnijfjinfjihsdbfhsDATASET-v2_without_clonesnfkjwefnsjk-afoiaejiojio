//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTISTS 100
#define MAX_ALBUMS 100
#define MAX_SONGS 100

typedef struct {
  char name[20];
  char genre[20];
  int year;
} Artist;

typedef struct {
  char title[20];
  int year;
  int length;
} Album;

typedef struct {
  char title[20];
  int length;
  int track;
} Song;

void print_artist(Artist artist) {
  printf("%s - %s (%d)\n", artist.name, artist.genre, artist.year);
}

void print_album(Album album) {
  printf("%s - %d (%d)\n", album.title, album.year, album.length);
}

void print_song(Song song) {
  printf("%s - %d (%d)\n", song.title, song.length, song.track);
}

void add_artist(Artist *artists, int *num_artists, char *name, char *genre, int year) {
  if (*num_artists >= MAX_ARTISTS) {
    printf("Cannot add artist, the artist list is full.\n");
    return;
  }
  strcpy(artists[*num_artists].name, name);
  strcpy(artists[*num_artists].genre, genre);
  artists[*num_artists].year = year;
  (*num_artists)++;
}

void add_album(Album *albums, int *num_albums, char *title, int year, int length) {
  if (*num_albums >= MAX_ALBUMS) {
    printf("Cannot add album, the album list is full.\n");
    return;
  }
  strcpy(albums[*num_albums].title, title);
  albums[*num_albums].year = year;
  albums[*num_albums].length = length;
  (*num_albums)++;
}

void add_song(Song *songs, int *num_songs, char *title, int length, int track) {
  if (*num_songs >= MAX_SONGS) {
    printf("Cannot add song, the song list is full.\n");
    return;
  }
  strcpy(songs[*num_songs].title, title);
  songs[*num_songs].length = length;
  songs[*num_songs].track = track;
  (*num_songs)++;
}

void print_artists(Artist *artists, int num_artists) {
  printf("Artists:\n");
  for (int i = 0; i < num_artists; i++) {
    print_artist(artists[i]);
  }
}

void print_albums(Album *albums, int num_albums) {
  printf("Albums:\n");
  for (int i = 0; i < num_albums; i++) {
    print_album(albums[i]);
  }
}

void print_songs(Song *songs, int num_songs) {
  printf("Songs:\n");
  for (int i = 0; i < num_songs; i++) {
    print_song(songs[i]);
  }
}

int main() {
  Artist artists[MAX_ARTISTS];
  int num_artists = 0;
  Album albums[MAX_ALBUMS];
  int num_albums = 0;
  Song songs[MAX_SONGS];
  int num_songs = 0;

  add_artist(artists, &num_artists, "The Beatles", "Rock", 1965);
  add_album(albums, &num_albums, "Sgt. Pepper's Lonely Hearts Club Band", 1967, 32);
  add_song(songs, &num_songs, "A Day in the Life", 3, 1);

  print_artists(artists, num_artists);
  print_albums(albums, num_albums);
  print_songs(songs, num_songs);

  return 0;
}