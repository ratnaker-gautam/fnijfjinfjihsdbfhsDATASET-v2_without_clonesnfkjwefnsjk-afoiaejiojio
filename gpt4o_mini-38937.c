//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 5

typedef struct {
    char title[100];
    char director[100];
    int year;
    double ratings[MAX_RATINGS];
    int ratingCount;
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int movieCount;
} MovieDatabase;

void initializeDatabase(MovieDatabase *db) {
    db->movieCount = 0;
}

void addMovie(MovieDatabase *db, char *title, char *director, int year) {
    if (db->movieCount < MAX_MOVIES) {
        Movie *newMovie = &db->movies[db->movieCount++];
        snprintf(newMovie->title, sizeof(newMovie->title), "%s", title);
        snprintf(newMovie->director, sizeof(newMovie->director), "%s", director);
        newMovie->year = year;
        newMovie->ratingCount = 0;
    } else {
        printf("Database is full! Can't add more movies.\n");
    }
}

void addRating(Movie *movie, double rating) {
    if (movie->ratingCount < MAX_RATINGS) {
        movie->ratings[movie->ratingCount++] = rating;
    } else {
        printf("Maximum ratings reached for '%s'.\n", movie->title);
    }
}

double calculateAverageRating(Movie *movie) {
    if (movie->ratingCount == 0) {
        return 0; // Avoid division by zero
    }
    double sum = 0;
    for (int i = 0; i < movie->ratingCount; i++) {
        sum += movie->ratings[i];
    }
    return sum / movie->ratingCount;
}

void printMovieInfo(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Year: %d\n", movie->year);
    printf("Ratings: ");
    for(int i = 0; i < movie->ratingCount; i++) {
        printf("%.2f ", movie->ratings[i]);
    }
    printf("\nAverage Rating: %.2f\n\n", calculateAverageRating(movie));
}

void displayMovies(const MovieDatabase *db) {
    for (int i = 0; i < db->movieCount; i++) {
        printMovieInfo(&db->movies[i]);
    }
}

void rateMovie(MovieDatabase *db, int movieIndex, double rating) {
    if (movieIndex >= 0 && movieIndex < db->movieCount) {
        addRating(&db->movies[movieIndex], rating);
        printf("Added rating %.2f to '%s'.\n", rating, db->movies[movieIndex].title);
    } else {
        printf("Invalid movie index!\n");
    }
}

int main() {
    MovieDatabase db;
    initializeDatabase(&db);
    addMovie(&db, "Inception", "Christopher Nolan", 2010);
    addMovie(&db, "The Matrix", "Lana & Lilly Wachowski", 1999);
    addMovie(&db, "Interstellar", "Christopher Nolan", 2014);

    rateMovie(&db, 0, 9.0);
    rateMovie(&db, 0, 8.7);
    rateMovie(&db, 1, 9.5);
    rateMovie(&db, 2, 8.5);
    rateMovie(&db, 2, 9.2);
    rateMovie(&db, 2, 8.7);

    printf("Movie Database:\n");
    displayMovies(&db);

    return 0;
}