//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: puzzling
// A unique C Movie Rating System example program in a puzzling style

#include <stdio.h>

// Define a structure to represent a movie
struct Movie {
  char title[50];
  int year;
  char genre[20];
  char director[50];
  float rating;
};

// Define a structure to represent a user
struct User {
  char name[50];
  int age;
  char favorite_genre[20];
  struct Movie *favorite_movie;
};

// Function to print a movie
void print_movie(struct Movie *movie) {
  printf("Title: %s\n", movie->title);
  printf("Year: %d\n", movie->year);
  printf("Genre: %s\n", movie->genre);
  printf("Director: %s\n", movie->director);
  printf("Rating: %.1f\n", movie->rating);
}

// Function to print a user
void print_user(struct User *user) {
  printf("Name: %s\n", user->name);
  printf("Age: %d\n", user->age);
  printf("Favorite genre: %s\n", user->favorite_genre);
  printf("Favorite movie: ");
  print_movie(user->favorite_movie);
}

// Function to rate a movie
void rate_movie(struct Movie *movie, float rating) {
  movie->rating = rating;
}

// Function to get the average rating of a movie
float get_avg_rating(struct Movie *movie) {
  return movie->rating;
}

int main() {
  // Initialize the movie and user structures
  struct Movie movie = {
    .title = "The Shawshank Redemption",
    .year = 1994,
    .genre = "Drama",
    .director = "Frank Darabont",
    .rating = 0.0
  };

  struct User user = {
    .name = "John Doe",
    .age = 30,
    .favorite_genre = "Action",
    .favorite_movie = &movie
  };

  // Print the movie and user information
  print_movie(&movie);
  print_user(&user);

  // Rate the movie
  rate_movie(&movie, 8.5);

  // Print the updated movie information
  print_movie(&movie);

  // Get the average rating of the movie
  float avg_rating = get_avg_rating(&movie);

  // Print the average rating
  printf("Average rating: %.1f\n", avg_rating);

  return 0;
}