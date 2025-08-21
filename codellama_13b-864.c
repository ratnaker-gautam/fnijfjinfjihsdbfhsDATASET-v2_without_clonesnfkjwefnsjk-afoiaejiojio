//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 50
#define MAX_ALBUMS 10
#define MAX_YEARS 5

typedef struct {
  char name[50];
  char artist[50];
  char album[50];
  int year;
  int length;
} Song;

typedef struct {
  char name[50];
  int num_songs;
  Song songs[MAX_SONGS];
} Artist;

typedef struct {
  char name[50];
  int num_artists;
  Artist artists[MAX_ARTISTS];
} Album;

typedef struct {
  char name[50];
  int num_albums;
  Album albums[MAX_ALBUMS];
} Year;

typedef struct {
  char name[50];
  int num_years;
  Year years[MAX_YEARS];
} MusicLibrary;

void add_song(MusicLibrary *lib, Song *song) {
  Artist *artist = NULL;
  Album *album = NULL;
  Year *year = NULL;
  for (int i = 0; i < lib->num_years; i++) {
    if (strcmp(song->year, lib->years[i].name) == 0) {
      year = &lib->years[i];
      break;
    }
  }
  if (year == NULL) {
    year = &lib->years[lib->num_years++];
    strcpy(year->name, song->year);
  }
  for (int i = 0; i < year->num_albums; i++) {
    if (strcmp(song->album, year->albums[i].name) == 0) {
      album = &year->albums[i];
      break;
    }
  }
  if (album == NULL) {
    album = &year->albums[year->num_albums++];
    strcpy(album->name, song->album);
  }
  for (int i = 0; i < album->num_artists; i++) {
    if (strcmp(song->artist, album->artists[i].name) == 0) {
      artist = &album->artists[i];
      break;
    }
  }
  if (artist == NULL) {
    artist = &album->artists[album->num_artists++];
    strcpy(artist->name, song->artist);
  }
  for (int i = 0; i < artist->num_songs; i++) {
    if (strcmp(song->name, artist->songs[i].name) == 0) {
      return;
    }
  }
  strcpy(artist->songs[artist->num_songs++].name, song->name);
}

void print_music_library(MusicLibrary *lib) {
  printf("Music Library:\n");
  for (int i = 0; i < lib->num_years; i++) {
    printf("  Year: %s\n", lib->years[i].name);
    for (int j = 0; j < lib->years[i].num_albums; j++) {
      printf("    Album: %s\n", lib->years[i].albums[j].name);
      for (int k = 0; k < lib->years[i].albums[j].num_artists; k++) {
        printf("      Artist: %s\n", lib->years[i].albums[j].artists[k].name);
        for (int l = 0; l < lib->years[i].albums[j].artists[k].num_songs; l++) {
          printf("        Song: %s\n", lib->years[i].albums[j].artists[k].songs[l].name);
        }
      }
    }
  }
}

int main() {
  MusicLibrary lib;
  lib.num_years = 0;
  Song song;
  strcpy(song.name, "Song 1");
  strcpy(song.artist, "Artist 1");
  strcpy(song.album, "Album 1");
  song.year = 2020;
  song.length = 200;
  add_song(&lib, &song);
  strcpy(song.name, "Song 2");
  strcpy(song.artist, "Artist 2");
  strcpy(song.album, "Album 2");
  song.year = 2021;
  song.length = 300;
  add_song(&lib, &song);
  print_music_library(&lib);
  return 0;
}