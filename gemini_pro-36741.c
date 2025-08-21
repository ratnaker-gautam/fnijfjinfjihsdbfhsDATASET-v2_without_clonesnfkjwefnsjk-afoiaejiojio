//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10

struct Movie {
  char title[100];
  char genre[100];
  int year;
  double rating;
};

struct Rating {
  int userId;
  int movieId;
  int rating;
};

// Prototypes
void addMovie(struct Movie *movies, int *numMovies, char *title, char *genre, int year, double rating);
void addRating(struct Rating *ratings, int *numRatings, int userId, int movieId, int rating);
void printMovies(struct Movie *movies, int numMovies);
void printRatings(struct Rating *ratings, int numRatings);
void highestRatedMovie(struct Movie *movies, int numMovies);
void lowestRatedMovie(struct Movie *movies, int numMovies);

int main() {
  // Initialize the arrays of movies and ratings
  struct Movie movies[MAX_MOVIES];
  int numMovies = 0;

  struct Rating ratings[MAX_RATINGS];
  int numRatings = 0;

  // Add some movies and ratings
  addMovie(movies, &numMovies, "The Shawshank Redemption", "Drama", 1994, 9.3);
  addMovie(movies, &numMovies, "The Godfather", "Crime", 1972, 9.2);
  addMovie(movies, &numMovies, "The Dark Knight", "Action", 2008, 9.0);
  addMovie(movies, &numMovies, "12 Angry Men", "Drama", 1957, 9.0);
  addMovie(movies, &numMovies, "The Lord of the Rings: The Return of the King", "Fantasy", 2003, 8.9);

  addRating(ratings, &numRatings, 1, 1, 5);
  addRating(ratings, &numRatings, 2, 1, 4);
  addRating(ratings, &numRatings, 3, 2, 5);
  addRating(ratings, &numRatings, 4, 2, 4);
  addRating(ratings, &numRatings, 5, 3, 5);
  addRating(ratings, &numRatings, 6, 3, 4);
  addRating(ratings, &numRatings, 7, 4, 5);
  addRating(ratings, &numRatings, 8, 4, 4);
  addRating(ratings, &numRatings, 9, 5, 5);
  addRating(ratings, &numRatings, 10, 5, 4);

  // Print the movies and ratings
  printMovies(movies, numMovies);
  printRatings(ratings, numRatings);

  // Find the highest and lowest rated movies
  highestRatedMovie(movies, numMovies);
  lowestRatedMovie(movies, numMovies);

  return 0;
}

void addMovie(struct Movie *movies, int *numMovies, char *title, char *genre, int year, double rating) {
  // Check if the array is full
  if (*numMovies >= MAX_MOVIES) {
    printf("Error: The array of movies is full.\n");
    return;
  }

  // Copy the data into the array
  strcpy(movies[*numMovies].title, title);
  strcpy(movies[*numMovies].genre, genre);
  movies[*numMovies].year = year;
  movies[*numMovies].rating = rating;

  // Increment the number of movies
  (*numMovies)++;
}

void addRating(struct Rating *ratings, int *numRatings, int userId, int movieId, int rating) {
  // Check if the array is full
  if (*numRatings >= MAX_RATINGS) {
    printf("Error: The array of ratings is full.\n");
    return;
  }

  // Copy the data into the array
  ratings[*numRatings].userId = userId;
  ratings[*numRatings].movieId = movieId;
  ratings[*numRatings].rating = rating;

  // Increment the number of ratings
  (*numRatings)++;
}

void printMovies(struct Movie *movies, int numMovies) {
  printf("Movies:\n");
  for (int i = 0; i < numMovies; i++) {
    printf("%s (%s, %d, %.1f)\n", movies[i].title, movies[i].genre, movies[i].year, movies[i].rating);
  }
}

void printRatings(struct Rating *ratings, int numRatings) {
  printf("Ratings:\n");
  for (int i = 0; i < numRatings; i++) {
    printf("User %d rated movie %d with a rating of %d.\n", ratings[i].userId, ratings[i].movieId, ratings[i].rating);
  }
}

void highestRatedMovie(struct Movie *movies, int numMovies) {
  // Find the highest rated movie
  double highestRating = 0.0;
  int highestRatedMovieIndex = -1;
  for (int i = 0; i < numMovies; i++) {
    if (movies[i].rating > highestRating) {
      highestRating = movies[i].rating;
      highestRatedMovieIndex = i;
    }
  }

  // Print the highest rated movie
  if (highestRatedMovieIndex != -1) {
    printf("The highest rated movie is: %s (%.1f)\n", movies[highestRatedMovieIndex].title, movies[highestRatedMovieIndex].rating);
  } else {
    printf("Error: No movies found.\n");
  }
}

void lowestRatedMovie(struct Movie *movies, int numMovies) {
  // Find the lowest rated movie
  double lowestRating = 10.0;
  int lowestRatedMovieIndex = -1;
  for (int i = 0; i < numMovies; i++) {
    if (movies[i].rating < lowestRating) {
      lowestRating = movies[i].rating;
      lowestRatedMovieIndex = i;
    }
  }

  // Print the lowest rated movie
  if (lowestRatedMovieIndex != -1) {
    printf("The lowest rated movie is: %s (%.1f)\n", movies[lowestRatedMovieIndex].title, movies[lowestRatedMovieIndex].rating);
  } else {
    printf("Error: No movies found.\n");
  }
}