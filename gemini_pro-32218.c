//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

typedef struct song {
  char title[50];
  char artist[50];
  char album[50];
  int year;
  int track_number;
} song_t;

typedef struct artist {
  char name[50];
  char genre[50];
  int num_songs;
  song_t *songs;
} artist_t;

typedef struct album {
  char title[50];
  char artist[50];
  int year;
  int num_songs;
  song_t *songs;
} album_t;

song_t songs[MAX_SONGS];
artist_t artists[MAX_ARTISTS];
album_t albums[MAX_ALBUMS];

int num_songs = 0;
int num_artists = 0;
int num_albums = 0;

void add_song(char *title, char *artist, char *album, int year, int track_number) {
  strcpy(songs[num_songs].title, title);
  strcpy(songs[num_songs].artist, artist);
  strcpy(songs[num_songs].album, album);
  songs[num_songs].year = year;
  songs[num_songs].track_number = track_number;

  num_songs++;
}

void add_artist(char *name, char *genre) {
  strcpy(artists[num_artists].name, name);
  strcpy(artists[num_artists].genre, genre);
  artists[num_artists].num_songs = 0;
  artists[num_artists].songs = NULL;

  num_artists++;
}

void add_album(char *title, char *artist, int year) {
  strcpy(albums[num_albums].title, title);
  strcpy(albums[num_albums].artist, artist);
  albums[num_albums].year = year;
  albums[num_albums].num_songs = 0;
  albums[num_albums].songs = NULL;

  num_albums++;
}

void print_songs() {
  for (int i = 0; i < num_songs; i++) {
    printf("%s by %s from the album %s (%d)\n", songs[i].title, songs[i].artist, songs[i].album, songs[i].year);
  }
}

void print_artists() {
  for (int i = 0; i < num_artists; i++) {
    printf("%s (%s)\n", artists[i].name, artists[i].genre);
  }
}

void print_albums() {
  for (int i = 0; i < num_albums; i++) {
    printf("%s by %s (%d)\n", albums[i].title, albums[i].artist, albums[i].year);
  }
}

int main() {
  add_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
  add_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 4);
  add_song("Hotel California", "Eagles", "Hotel California", 1976, 3);
  add_song("Imagine", "John Lennon", "Imagine", 1971, 1);
  add_song("Strawberry Fields Forever", "The Beatles", "Sgt. Pepper's Lonely Hearts Club Band", 1967, 7);

  add_artist("Queen", "Rock");
  add_artist("Led Zeppelin", "Rock");
  add_artist("Eagles", "Rock");
  add_artist("John Lennon", "Pop");
  add_artist("The Beatles", "Rock");

  add_album("A Night at the Opera", "Queen", 1975);
  add_album("Led Zeppelin IV", "Led Zeppelin", 1971);
  add_album("Hotel California", "Eagles", 1976);
  add_album("Imagine", "John Lennon", 1971);
  add_album("Sgt. Pepper's Lonely Hearts Club Band", "The Beatles", 1967);

  print_songs();
  print_artists();
  print_albums();

  return 0;
}