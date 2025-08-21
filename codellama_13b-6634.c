//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: romantic
// movie_rating_system.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the rating system
typedef enum {
  G,
  PG,
  PG13,
  R,
  NC17
} rating_t;

// Define the movie structure
typedef struct {
  char title[100];
  rating_t rating;
} movie_t;

// Print the movie information
void print_movie(movie_t movie) {
  printf("Title: %s\n", movie.title);
  switch (movie.rating) {
    case G:
      printf("Rating: G\n");
      break;
    case PG:
      printf("Rating: PG\n");
      break;
    case PG13:
      printf("Rating: PG-13\n");
      break;
    case R:
      printf("Rating: R\n");
      break;
    case NC17:
      printf("Rating: NC-17\n");
      break;
    default:
      printf("Rating: Unknown\n");
      break;
  }
}

int main(void) {
  // Initialize the movie structure
  movie_t movie;
  strcpy(movie.title, "The Notebook");
  movie.rating = G;

  // Print the movie information
  print_movie(movie);

  return 0;
}