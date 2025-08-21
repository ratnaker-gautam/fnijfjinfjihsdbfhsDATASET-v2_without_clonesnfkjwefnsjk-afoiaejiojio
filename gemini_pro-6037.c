//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MIN_RATING 0.0
#define MAX_RATING 10.0
#define NUM_RATINGS 10

typedef struct {
  char *title;
  double rating;
} Movie;

void print_movie(Movie movie) {
  printf("%s: %.1f\n", movie.title, movie.rating);
}

int compare_movies(const void *a, const void *b) {
  Movie *movie1 = (Movie *)a;
  Movie *movie2 = (Movie *)b;

  return movie2->rating - movie1->rating;
}

int main() {
  // Create an array of movies
  Movie movies[] = {
    {"The Shawshank Redemption", 9.3},
    {"The Godfather", 9.2},
    {"The Dark Knight", 9.0},
    {"12 Angry Men", 9.0},
    {"Schindler's List", 9.0},
    {"The Lord of the Rings: The Return of the King", 9.0},
    {"Pulp Fiction", 8.9},
    {"The Good, the Bad and the Ugly", 8.8},
    {"The Godfather Part II", 8.5},
    {"The Dark Knight Rises", 8.4}
  };

  // Print the original list of movies
  printf("Original list of movies:\n");
  for (int i = 0; i < NUM_RATINGS; i++) {
    print_movie(movies[i]);
  }

  // Sort the movies by rating
  qsort(movies, NUM_RATINGS, sizeof(Movie), compare_movies);

  // Print the sorted list of movies
  printf("\nSorted list of movies:\n");
  for (int i = 0; i < NUM_RATINGS; i++) {
    print_movie(movies[i]);
  }

  return 0;
}