//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: automated
#include <stdio.h>
#include <string.h>

#define MOVIE_MAX_TITLE_LEN 100
#define MOVIE_MAX_GENRES_LEN 100
#define MPAA_RATINGS_COUNT 6
#define MPAA_RATINGS_MIN "G"
#define MPAA_RATINGS_MAX "NC-17"

typedef struct {
  char title[MOVIE_MAX_TITLE_LEN + 1];
  char genres[MOVIE_MAX_GENRES_LEN + 1];
  char mpaaRating[4];
  int releaseYear;
  float rating;
  int userRatingCount;
} Movie;

Movie movies[100];
int moviesCount = 0;

void addMovie(char *title, char *genres, char *mpaaRating, int releaseYear, float rating, int userRatingCount) {
  strcpy(movies[moviesCount].title, title);
  strcpy(movies[moviesCount].genres, genres);
  strcpy(movies[moviesCount].mpaaRating, mpaaRating);
  movies[moviesCount].releaseYear = releaseYear;
  movies[moviesCount].rating = rating;
  movies[moviesCount].userRatingCount = userRatingCount;
  moviesCount++;
}

int main() {
  addMovie("The Shawshank Redemption", "Drama", "R", 1994, 9.3, 2500000);
  addMovie("The Godfather", "Crime", "R", 1972, 9.2, 2000000);
  addMovie("The Dark Knight", "Action", "PG-13", 2008, 9.0, 2300000);
  addMovie("12 Angry Men", "Drama", "PG-13", 1957, 9.0, 1500000);
  addMovie("Schindler's List", "Drama", "R", 1993, 9.0, 2100000);
  addMovie("The Lord of the Rings: The Return of the King", "Adventure", "PG-13", 2003, 9.0, 2400000);
  addMovie("Pulp Fiction", "Crime", "R", 1994, 8.9, 2200000);
  addMovie("Forrest Gump", "Drama", "PG-13", 1994, 8.8, 2300000);
  addMovie("The Matrix", "Action", "R", 1999, 8.7, 2100000);
  addMovie("Goodfellas", "Crime", "R", 1990, 8.7, 1900000);

  char input[100];
  while (1) {
    printf("Enter a movie title (or 'quit' to exit): ");
    scanf("%s", input);
    if (strcmp(input, "quit") == 0) {
      break;
    }

    int found = 0;
    for (int i = 0; i < moviesCount; i++) {
      if (strcmp(movies[i].title, input) == 0) {
        printf("Title: %s\n", movies[i].title);
        printf("Genres: %s\n", movies[i].genres);
        printf("MPAA rating: %s\n", movies[i].mpaaRating);
        printf("Release year: %d\n", movies[i].releaseYear);
        printf("Rating: %.1f\n", movies[i].rating);
        printf("User rating count: %d\n", movies[i].userRatingCount);
        found = 1;
        break;
      }
    }

    if (!found) {
      printf("Movie not found.\n");
    }
  }

  return 0;
}