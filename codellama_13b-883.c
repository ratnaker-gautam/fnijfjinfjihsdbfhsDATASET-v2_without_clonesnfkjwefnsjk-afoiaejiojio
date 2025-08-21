//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: safe
// A unique C Movie Rating System example program in a safe style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the rating system
typedef enum { G, PG, PG13, R } rating_t;

// Define the movie structure
typedef struct {
  char *title;
  rating_t rating;
} movie_t;

// Define the rating system labels
const char *rating_labels[] = {
  "G",
  "PG",
  "PG-13",
  "R"
};

// Define the movies
movie_t movies[] = {
  { "The Shawshank Redemption", G },
  { "The Godfather", PG13 },
  { "The Dark Knight", R },
  { "12 Angry Men", G },
  { "Schindler's List", PG },
  { "The Lord of the Rings: The Return of the King", PG13 }
};

// Function to print the movies
void print_movies(movie_t *movies, int num_movies) {
  for (int i = 0; i < num_movies; i++) {
    printf("%s: %s\n", movies[i].title, rating_labels[movies[i].rating]);
  }
}

// Function to search for a movie
int search_movie(movie_t *movies, int num_movies, const char *title) {
  for (int i = 0; i < num_movies; i++) {
    if (strcmp(movies[i].title, title) == 0) {
      return i;
    }
  }
  return -1;
}

// Function to rate a movie
int rate_movie(movie_t *movies, int num_movies, const char *title, rating_t rating) {
  int index = search_movie(movies, num_movies, title);
  if (index == -1) {
    return -1;
  }
  movies[index].rating = rating;
  return 0;
}

int main() {
  // Print the movies
  print_movies(movies, sizeof(movies) / sizeof(movie_t));

  // Rate a movie
  rate_movie(movies, sizeof(movies) / sizeof(movie_t), "The Shawshank Redemption", PG13);

  // Print the movies again
  print_movies(movies, sizeof(movies) / sizeof(movie_t));

  return 0;
}