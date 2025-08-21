//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LENGTH 100
#define GENRE_LENGTH 50
#define MAX_REVIEWS 10

typedef struct {
    char reviewerName[TITLE_LENGTH];
    int rating; // From 1 to 5
    char comment[TITLE_LENGTH];
} Review;

typedef struct {
    char title[TITLE_LENGTH];
    char genre[GENRE_LENGTH];
    float averageRating;
    int totalRatings;
    int numReviews;
    Review reviews[MAX_REVIEWS];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int movieCount;
} MovieDatabase;

void initializeDatabase(MovieDatabase *db) {
    db->movieCount = 0;
}

void addMovie(MovieDatabase *db, const char *title, const char *genre) {
    if (db->movieCount < MAX_MOVIES) {
        Movie *movie = &db->movies[db->movieCount];
        strncpy(movie->title, title, TITLE_LENGTH);
        strncpy(movie->genre, genre, GENRE_LENGTH);
        movie->averageRating = 0.0;
        movie->totalRatings = 0;
        movie->numReviews = 0;
        db->movieCount++;
        printf("Movie '%s' added successfully!\n", title);
    } else {
        printf("Movie database is full!\n");
    }
}

void addReview(MovieDatabase *db, const char *title, const char *reviewerName, int rating, const char *comment) {
    for (int i = 0; i < db->movieCount; i++) {
        if (strcmp(db->movies[i].title, title) == 0) {
            Movie *movie = &db->movies[i];
            if (movie->numReviews < MAX_REVIEWS && rating >= 1 && rating <= 5) {
                Review *review = &movie->reviews[movie->numReviews];
                strncpy(review->reviewerName, reviewerName, TITLE_LENGTH);
                review->rating = rating;
                strncpy(review->comment, comment, TITLE_LENGTH);
                
                movie->averageRating = (movie->averageRating * movie->totalRatings + rating) / (movie->totalRatings + 1);
                movie->totalRatings++;
                movie->numReviews++;
                
                printf("Review added for movie '%s' by %s with rating %d.\n", title, reviewerName, rating);
            } else {
                printf("Cannot add review. Either movie has too many reviews or rating is invalid.\n");
            }
            return;
        }
    }
    printf("Movie '%s' not found in the database.\n", title);
}

void displayMovies(const MovieDatabase *db) {
    printf("Movie Database:\n");
    for (int i = 0; i < db->movieCount; i++) {
        const Movie *movie = &db->movies[i];
        printf("Title: %s, Genre: %s, Average Rating: %.2f (%d reviews)\n",
               movie->title, movie->genre, movie->averageRating, movie->numReviews);
    }
}

void displayReviews(const MovieDatabase *db, const char *title) {
    for (int i = 0; i < db->movieCount; i++) {
        if (strcmp(db->movies[i].title, title) == 0) {
            const Movie *movie = &db->movies[i];
            printf("Reviews for '%s':\n", movie->title);
            for (int j = 0; j < movie->numReviews; j++) {
                const Review *review = &movie->reviews[j];
                printf("Reviewer: %s, Rating: %d, Comment: %s\n",
                       review->reviewerName, review->rating, review->comment);
            }
            return;
        }
    }
    printf("Movie '%s' not found for reviews.\n", title);
}

int main() {
    MovieDatabase db;
    initializeDatabase(&db);
    
    addMovie(&db, "Inception", "Sci-Fi");
    addMovie(&db, "The Godfather", "Crime");
    addMovie(&db, "The Dark Knight", "Action");
    
    addReview(&db, "Inception", "Alice", 5, "Mind-blowing!");
    addReview(&db, "Inception", "Bob", 4, "Great visuals but complex.");
    addReview(&db, "The Godfather", "Charlie", 5, "A timeless classic.");
    addReview(&db, "The Dark Knight", "Dave", 5, "Best superhero movie ever!");
    addReview(&db, "The Dark Knight", "Eve", 3, "Good, but a bit overrated.");

    displayMovies(&db);
    
    displayReviews(&db, "Inception");
    displayReviews(&db, "The Dark Knight");
    
    return 0;
}