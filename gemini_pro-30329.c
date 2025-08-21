//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10

typedef struct {
  char title[100];
  int ratings[MAX_RATINGS];
  int num_ratings;
} movie;

movie movies[MAX_MOVIES];
int num_movies;

void add_movie(char *title) {
  if (num_movies >= MAX_MOVIES) {
    printf("Error: Too many movies.\n");
    return;
  }

  strcpy(movies[num_movies].title, title);
  movies[num_movies].num_ratings = 0;
  num_movies++;
}

void add_rating(char *title, int rating) {
  int i;

  for (i = 0; i < num_movies; i++) {
    if (strcmp(movies[i].title, title) == 0) {
      if (movies[i].num_ratings >= MAX_RATINGS) {
        printf("Error: Too many ratings for movie %s.\n", title);
        return;
      }

      movies[i].ratings[movies[i].num_ratings++] = rating;
      return;
    }
  }

  printf("Error: Movie %s not found.\n", title);
}

int get_rating(char *title) {
  int i;

  for (i = 0; i < num_movies; i++) {
    if (strcmp(movies[i].title, title) == 0) {
      return movies[i].ratings[0];
    }
  }

  return -1;
}

int main() {
  char title[100];
  int rating;

  add_movie("The Shawshank Redemption");
  add_rating("The Shawshank Redemption", 9);
  add_rating("The Shawshank Redemption", 10);
  add_rating("The Shawshank Redemption", 9);

  add_movie("The Godfather");
  add_rating("The Godfather", 9);
  add_rating("The Godfather", 10);
  add_rating("The Godfather", 9);

  add_movie("The Dark Knight");
  add_rating("The Dark Knight", 9);
  add_rating("The Dark Knight", 9);
  add_rating("The Dark Knight", 8);

  add_movie("12 Angry Men");
  add_rating("12 Angry Men", 9);
  add_rating("12 Angry Men", 10);
  add_rating("12 Angry Men", 9);

  add_movie("Schindler's List");
  add_rating("Schindler's List", 9);
  add_rating("Schindler's List", 10);
  add_rating("Schindler's List", 9);

  printf("Enter the title of the movie you want to rate: ");
  scanf("%s", title);

  printf("Enter your rating for the movie: ");
  scanf("%d", &rating);

  add_rating(title, rating);

  printf("The average rating for %s is %d.\n", title, get_rating(title));

  return 0;
}