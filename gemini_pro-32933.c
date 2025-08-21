//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 128
#define MAX_GENRES_LEN 128
#define MAX_ACTORS_LEN 128

typedef struct {
  char title[MAX_TITLE_LEN];
  char genres[MAX_GENRES_LEN];
  char actors[MAX_ACTORS_LEN];
  int year;
  float rating;
} Movie;

int main() {
  Movie movies[] = {
    {
      .title = "The Shawshank Redemption",
      .genres = "Drama",
      .actors = "Tim Robbins, Morgan Freeman",
      .year = 1994,
      .rating = 9.3
    },
    {
      .title = "The Godfather",
      .genres = "Crime, Drama",
      .actors = "Marlon Brando, Al Pacino, James Caan",
      .year = 1972,
      .rating = 9.2
    },
    {
      .title = "The Dark Knight",
      .genres = "Action, Crime, Drama",
      .actors = "Christian Bale, Heath Ledger, Aaron Eckhart",
      .year = 2008,
      .rating = 9.0
    },
    {
      .title = "12 Angry Men",
      .genres = "Drama",
      .actors = "Henry Fonda, Lee J. Cobb, Martin Balsam",
      .year = 1957,
      .rating = 8.9
    },
    {
      .title = "Schindler's List",
      .genres = "Drama, History, War",
      .actors = "Liam Neeson, Ralph Fiennes, Ben Kingsley",
      .year = 1993,
      .rating = 8.9
    },
  };

  // Print the movie titles and ratings
  for (int i = 0; i < sizeof(movies) / sizeof(Movie); i++) {
    printf("%s: %.1f\n", movies[i].title, movies[i].rating);
  }

  return 0;
}