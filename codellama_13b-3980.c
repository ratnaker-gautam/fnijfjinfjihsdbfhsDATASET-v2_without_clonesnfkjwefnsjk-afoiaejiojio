//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: scalable
// Movie Rating System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store movie information
typedef struct {
  char name[50];
  int year;
  char genre[50];
  float rating;
} Movie;

// Function to display movie information
void display_movie(Movie movie) {
  printf("Movie: %s (%d)\n", movie.name, movie.year);
  printf("Genre: %s\n", movie.genre);
  printf("Rating: %f\n", movie.rating);
}

// Function to calculate the average rating of a movie
float calculate_average_rating(Movie movie) {
  float total = 0;
  for (int i = 0; i < 10; i++) {
    total += movie.rating;
  }
  return total / 10;
}

// Function to add a new movie to the system
void add_movie(Movie* movies, int* count, Movie new_movie) {
  // Check if the array is full
  if (*count >= 10) {
    printf("Movie database is full\n");
    return;
  }

  // Add the new movie to the array
  movies[*count] = new_movie;
  (*count)++;
}

// Function to search for a movie in the system
Movie* search_movie(Movie* movies, int count, char* name) {
  // Check if the movie exists in the array
  for (int i = 0; i < count; i++) {
    if (strcmp(movies[i].name, name) == 0) {
      return &movies[i];
    }
  }

  // If the movie is not found, return NULL
  return NULL;
}

// Function to update the rating of a movie
void update_rating(Movie* movie, float new_rating) {
  // Check if the rating is valid
  if (new_rating < 0 || new_rating > 10) {
    printf("Invalid rating\n");
    return;
  }

  // Update the rating of the movie
  movie->rating = new_rating;
}

// Function to remove a movie from the system
void remove_movie(Movie* movies, int* count, char* name) {
  // Find the index of the movie to be removed
  int index = -1;
  for (int i = 0; i < *count; i++) {
    if (strcmp(movies[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  // Check if the movie exists in the array
  if (index == -1) {
    printf("Movie not found\n");
    return;
  }

  // Remove the movie from the array
  for (int i = index; i < *count - 1; i++) {
    movies[i] = movies[i + 1];
  }
  (*count)--;
}

int main() {
  // Create an array to store movies
  Movie movies[10];
  int count = 0;

  // Add movies to the system
  Movie movie1 = {"The Shawshank Redemption", 1994, "Drama", 9.3};
  add_movie(movies, &count, movie1);

  Movie movie2 = {"The Godfather", 1972, "Crime", 9.2};
  add_movie(movies, &count, movie2);

  Movie movie3 = {"The Dark Knight", 2008, "Action", 9.0};
  add_movie(movies, &count, movie3);

  // Display movies
  for (int i = 0; i < count; i++) {
    display_movie(movies[i]);
    printf("\n");
  }

  // Search for a movie
  Movie* movie4 = search_movie(movies, count, "The Godfather");
  if (movie4 != NULL) {
    printf("Found The Godfather\n");
  } else {
    printf("Movie not found\n");
  }

  // Update the rating of a movie
  Movie* movie5 = search_movie(movies, count, "The Dark Knight");
  if (movie5 != NULL) {
    update_rating(movie5, 8.5);
  }

  // Remove a movie
  remove_movie(movies, &count, "The Godfather");

  // Display movies again
  for (int i = 0; i < count; i++) {
    display_movie(movies[i]);
    printf("\n");
  }

  return 0;
}