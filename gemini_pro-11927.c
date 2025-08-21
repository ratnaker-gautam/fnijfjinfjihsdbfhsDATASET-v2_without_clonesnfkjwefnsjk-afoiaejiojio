//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ARTISTS 100
#define MAX_ALBUMS 100

typedef struct artist {
  char *name;
  char *country;
  char *style;
} artist;

typedef struct album {
  char *title;
  char *artist;
  char *genre;
  char *year;
} album;

typedef struct song {
  char *title;
  char *artist;
  char *album;
  char *composer;
  char *year;
} song;

artist artists[MAX_ARTISTS];
album albums[MAX_ALBUMS];
song songs[MAX_SONGS];

int num_artists = 0;
int num_albums = 0;
int num_songs = 0;

void add_artist(char *name, char *country, char *style) {
  artists[num_artists].name = strdup(name);
  artists[num_artists].country = strdup(country);
  artists[num_artists].style = strdup(style);
  num_artists++;
}

void add_album(char *title, char *artist, char *genre, char *year) {
  albums[num_albums].title = strdup(title);
  albums[num_albums].artist = strdup(artist);
  albums[num_albums].genre = strdup(genre);
  albums[num_albums].year = strdup(year);
  num_albums++;
}

void add_song(char *title, char *artist, char *album, char *composer, char *year) {
  songs[num_songs].title = strdup(title);
  songs[num_songs].artist = strdup(artist);
  songs[num_songs].album = strdup(album);
  songs[num_songs].composer = strdup(composer);
  songs[num_songs].year = strdup(year);
  num_songs++;
}

void print_artist(artist *a) {
  printf("Name: %s\n", a->name);
  printf("Country: %s\n", a->country);
  printf("Style: %s\n", a->style);
}

void print_album(album *a) {
  printf("Title: %s\n", a->title);
  printf("Artist: %s\n", a->artist);
  printf("Genre: %s\n", a->genre);
  printf("Year: %s\n", a->year);
}

void print_song(song *s) {
  printf("Title: %s\n", s->title);
  printf("Artist: %s\n", s->artist);
  printf("Album: %s\n", s->album);
  printf("Composer: %s\n", s->composer);
  printf("Year: %s\n", s->year);
}

void print_all_artists() {
  for (int i = 0; i < num_artists; i++) {
    print_artist(&artists[i]);
    printf("\n");
  }
}

void print_all_albums() {
  for (int i = 0; i < num_albums; i++) {
    print_album(&albums[i]);
    printf("\n");
  }
}

void print_all_songs() {
  for (int i = 0; i < num_songs; i++) {
    print_song(&songs[i]);
    printf("\n");
  }
}

int main() {
  // Add some artists, albums, and songs to the library.

  add_artist("The Beatles", "United Kingdom", "Rock");
  add_artist("The Rolling Stones", "United Kingdom", "Rock");
  add_artist("Bob Dylan", "United States", "Folk");
  add_artist("Jimi Hendrix", "United States", "Rock");
  add_artist("The Who", "United Kingdom", "Rock");

  add_album("Sgt. Pepper's Lonely Hearts Club Band", "The Beatles", "Rock", "1967");
  add_album("Sticky Fingers", "The Rolling Stones", "Rock", "1971");
  add_album("Highway 61 Revisited", "Bob Dylan", "Folk", "1965");
  add_album("Are You Experienced", "Jimi Hendrix", "Rock", "1967");
  add_album("Who's Next", "The Who", "Rock", "1971");

  add_song("A Day in the Life", "The Beatles", "Sgt. Pepper's Lonely Hearts Club Band", "Lennon-McCartney", "1967");
  add_song("Brown Sugar", "The Rolling Stones", "Sticky Fingers", "Jagger-Richards", "1971");
  add_song("Like a Rolling Stone", "Bob Dylan", "Highway 61 Revisited", "Dylan", "1965");
  add_song("Purple Haze", "Jimi Hendrix", "Are You Experienced", "Hendrix", "1967");
  add_song("My Generation", "The Who", "Who's Next", "Townshend", "1971");

  // Print out the entire library.

  printf("Artists:\n");
  print_all_artists();

  printf("\nAlbums:\n");
  print_all_albums();

  printf("\nSongs:\n");
  print_all_songs();

  return 0;
}