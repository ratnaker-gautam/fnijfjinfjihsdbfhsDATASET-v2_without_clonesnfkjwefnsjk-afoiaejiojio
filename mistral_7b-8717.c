//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
  char title[100];
  float rating;
  int year;
} Movie;

typedef struct {
  char name[50];
  int age;
  float avg_rating;
  Movie movies[10];
  int num_movies;
} Critic;

void print_movies(Movie movies[], int num_movies) {
  for (int i = 0; i < num_movies; i++) {
    printf("%s (%d) - %.2f\n", movies[i].title, movies[i].year, movies[i].rating);
  }
}

void add_movie(Critic* critic, Movie movie) {
  if (critic->num_movies < 10) {
    critic->movies[critic->num_movies] = movie;
    critic->num_movies++;
  } else {
    printf("You have reached the maximum number of movies.\n");
  }
}

void calculate_avg_rating(Critic* critic) {
  float sum = 0.0;
  for (int i = 0; i < critic->num_movies; i++) {
    sum += critic->movies[i].rating;
  }
  critic->avg_rating = sum / critic->num_movies;
}

int main() {
  Critic lovelace = {"Ada Lovelace", 25, 0.0};
  Movie movie;

  strcpy(movie.title, "Ada Lovelace's Analysis of Reality");
  movie.year = 1851;
  movie.rating = 10.0;

  add_movie(&lovelace, movie);
  print_movies(lovelace.movies, lovelace.num_movies);

  printf("\nAdding a new movie...\n");
  strcpy(movie.title, "The Imitation Game");
  movie.year = 2014;
  movie.rating = 8.5;
  add_movie(&lovelace, movie);
  print_movies(lovelace.movies, lovelace.num_movies);

  calculate_avg_rating(&lovelace);
  printf("\nAverage rating: %.2f\n", lovelace.avg_rating);

  return 0;
}