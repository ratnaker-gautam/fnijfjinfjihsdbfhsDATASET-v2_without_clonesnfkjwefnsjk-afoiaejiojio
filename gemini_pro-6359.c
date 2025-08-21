//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structure for a movie rating
typedef struct {
  char title[100];
  int year;
  float rating;
} MovieRating;

// Function to compare two movie ratings
int compareMovieRatings(const void *a, const void *b) {
  MovieRating *movieRatingA = (MovieRating *)a;
  MovieRating *movieRatingB = (MovieRating *)b;

  // Compare the titles of the movies
  int titleComparison = strcmp(movieRatingA->title, movieRatingB->title);
  if (titleComparison != 0) {
    return titleComparison;
  }

  // Compare the years of the movies
  int yearComparison = movieRatingA->year - movieRatingB->year;
  if (yearComparison != 0) {
    return yearComparison;
  }

  // Compare the ratings of the movies
  float ratingComparison = movieRatingA->rating - movieRatingB->rating;
  if (ratingComparison != 0) {
    return ratingComparison;
  }

  // The movies are equal
  return 0;
}

// Function to print a movie rating
void printMovieRating(MovieRating *movieRating) {
  printf("%s (%d): %.1f\n", movieRating->title, movieRating->year, movieRating->rating);
}

// Main function
int main() {
  // Create an array of movie ratings
  MovieRating movieRatings[] = {
    {"The Shawshank Redemption", 1994, 9.3},
    {"The Godfather", 1972, 9.2},
    {"The Dark Knight", 2008, 9.0},
    {"12 Angry Men", 1957, 9.0},
    {"Schindler's List", 1993, 9.0},
    {"The Lord of the Rings: The Return of the King", 2003, 9.0},
    {"Pulp Fiction", 1994, 8.9},
    {"Forrest Gump", 1994, 8.8},
    {"The Matrix", 1999, 8.7},
    {"Star Wars: Episode V - The Empire Strikes Back", 1980, 8.7},
  };

  // Sort the array of movie ratings
  qsort(movieRatings, sizeof(movieRatings) / sizeof(MovieRating), sizeof(MovieRating), compareMovieRatings);

  // Print the sorted array of movie ratings
  for (int i = 0; i < sizeof(movieRatings) / sizeof(MovieRating); i++) {
    printMovieRating(&movieRatings[i]);
  }

  return 0;
}