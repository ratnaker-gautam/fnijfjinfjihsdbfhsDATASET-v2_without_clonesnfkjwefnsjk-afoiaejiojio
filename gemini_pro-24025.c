//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

struct song {
  char title[100];
  char artist[100];
  char album[100];
  int year;
  int track_number;
};

struct artist {
  char name[100];
  char genre[100];
  int num_songs;
  struct song *songs;
};

struct album {
  char title[100];
  char artist[100];
  int year;
  int num_songs;
  struct song *songs;
};

struct music_library {
  struct song songs[MAX_SONGS];
  struct artist artists[MAX_ARTISTS];
  struct album albums[MAX_ALBUMS];
  int num_songs;
  int num_artists;
  int num_albums;
};

void add_song(struct music_library *library, struct song *song) {
  if (library->num_songs >= MAX_SONGS) {
    printf("Error: too many songs.\n");
    return;
  }

  library->songs[library->num_songs++] = *song;
}

void add_artist(struct music_library *library, struct artist *artist) {
  if (library->num_artists >= MAX_ARTISTS) {
    printf("Error: too many artists.\n");
    return;
  }

  library->artists[library->num_artists++] = *artist;
}

void add_album(struct music_library *library, struct album *album) {
  if (library->num_albums >= MAX_ALBUMS) {
    printf("Error: too many albums.\n");
    return;
  }

  library->albums[library->num_albums++] = *album;
}

void print_library(struct music_library *library) {
  printf("Songs:\n");
  for (int i = 0; i < library->num_songs; i++) {
    printf("  %s by %s from %s (%d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].album, library->songs[i].year);
  }

  printf("\nArtists:\n");
  for (int i = 0; i < library->num_artists; i++) {
    printf("  %s (%s)\n", library->artists[i].name, library->artists[i].genre);
  }

  printf("\nAlbums:\n");
  for (int i = 0; i < library->num_albums; i++) {
    printf("  %s by %s (%d)\n", library->albums[i].title, library->albums[i].artist, library->albums[i].year);
  }
}

int main() {
  struct music_library library;

  library.num_songs = 0;
  library.num_artists = 0;
  library.num_albums = 0;

  struct song song1 = { "Paranoid", "Black Sabbath", "Paranoid", 1970, 1 };
  struct artist artist1 = { "Black Sabbath", "Heavy Metal", 1, &song1 };
  struct album album1 = { "Paranoid", "Black Sabbath", 1970, 1, &song1 };

  add_song(&library, &song1);
  add_artist(&library, &artist1);
  add_album(&library, &album1);

  print_library(&library);

  return 0;
}