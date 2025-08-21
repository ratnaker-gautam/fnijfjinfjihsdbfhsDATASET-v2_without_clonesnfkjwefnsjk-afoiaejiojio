//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

typedef struct {
  char title[50];
  char artist[50];
  char album[50];
  int year;
  int track_number;
} song_t;

typedef struct {
  char name[50];
  song_t *songs[MAX_SONGS];
  int num_songs;
} artist_t;

typedef struct {
  char title[50];
  artist_t *artists[MAX_ARTISTS];
  int num_artists;
  song_t *songs[MAX_SONGS];
  int num_songs;
} album_t;

song_t songs[MAX_SONGS];
artist_t artists[MAX_ARTISTS];
album_t albums[MAX_ALBUMS];

int num_songs = 0;
int num_artists = 0;
int num_albums = 0;

void add_song(song_t *song) {
  if (num_songs >= MAX_SONGS) {
    printf("Error: Too many songs.\n");
    return;
  }
  songs[num_songs++] = *song;
}

void add_artist(artist_t *artist) {
  if (num_artists >= MAX_ARTISTS) {
    printf("Error: Too many artists.\n");
    return;
  }
  artists[num_artists++] = *artist;
}

void add_album(album_t *album) {
  if (num_albums >= MAX_ALBUMS) {
    printf("Error: Too many albums.\n");
    return;
  }
  albums[num_albums++] = *album;
}

void print_songs() {
  for (int i = 0; i < num_songs; i++) {
    printf("%s by %s on %s (%d)\n", songs[i].title, songs[i].artist, songs[i].album, songs[i].year);
  }
}

void print_artists() {
  for (int i = 0; i < num_artists; i++) {
    printf("%s (%d songs)\n", artists[i].name, artists[i].num_songs);
  }
}

void print_albums() {
  for (int i = 0; i < num_albums; i++) {
    printf("%s (%d songs)\n", albums[i].title, albums[i].num_songs);
  }
}

int main() {
  // Add some songs to the library.
  song_t song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1};
  add_song(&song1);
  song_t song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1};
  add_song(&song2);
  song_t song3 = {"Hotel California", "The Eagles", "Hotel California", 1976, 1};
  add_song(&song3);

  // Add some artists to the library.
  artist_t artist1 = {"Queen", {&song1}, 1};
  add_artist(&artist1);
  artist_t artist2 = {"Led Zeppelin", {&song2}, 1};
  add_artist(&artist2);
  artist_t artist3 = {"The Eagles", {&song3}, 1};
  add_artist(&artist3);

  // Add some albums to the library.
  album_t album1 = {"A Night at the Opera", {&artist1}, 1, {&song1}, 1};
  add_album(&album1);
  album_t album2 = {"Led Zeppelin IV", {&artist2}, 1, {&song2}, 1};
  add_album(&album2);
  album_t album3 = {"Hotel California", {&artist3}, 1, {&song3}, 1};
  add_album(&album3);

  // Print the library.
  print_songs();
  printf("\n");
  print_artists();
  printf("\n");
  print_albums();

  return 0;
}