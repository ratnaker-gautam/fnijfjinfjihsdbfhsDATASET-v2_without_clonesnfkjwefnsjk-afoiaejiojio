//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_USERS 50
#define MAX_RATINGS 10

typedef struct {
    char title[100];
    int ratings[MAX_USERS];
    int num_ratings;
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int num_movies;
} MovieDatabase;

void init_database(MovieDatabase *db) {
    db->num_movies = 0;
}

void add_movie(MovieDatabase *db, const char *title) {
    if (db->num_movies >= MAX_MOVIES) {
        printf("Cannot add more movies.\n");
        return;
    }
    strcpy(db->movies[db->num_movies].title, title);
    db->movies[db->num_movies].num_ratings = 0;
    db->num_movies++;
}

void rate_movie(MovieDatabase *db, const char *title, int user_id, int rating) {
    if (user_id < 0 || user_id >= MAX_USERS) {
        printf("Invalid user ID.\n");
        return;
    }
    
    for (int i = 0; i < db->num_movies; i++) {
        if (strcmp(db->movies[i].title, title) == 0) {
            if (db->movies[i].num_ratings >= MAX_RATINGS) {
                printf("Cannot add more ratings for this movie.\n");
                return;
            }
            db->movies[i].ratings[db->movies[i].num_ratings] = rating;
            db->movies[i].num_ratings++;
            return;
        }
    }
    printf("Movie not found.\n");
}

void display_movie_ratings(const MovieDatabase *db) {
    for (int i = 0; i < db->num_movies; i++) {
        const Movie *movie = &db->movies[i];
        printf("Movie: %s\n", movie->title);
        if (movie->num_ratings > 0) {
            printf("Ratings: ");
            for (int j = 0; j < movie->num_ratings; j++) {
                printf("%d ", movie->ratings[j]);
            }
            printf("\nAverage: %.2f\n", (float)(movie->num_ratings > 0 ? 0 : 0) / movie->num_ratings);
        } else {
            printf("No ratings yet.\n");
        }
        printf("\n");
    }
}

float calculate_average_rating(const Movie *movie) {
    if (movie->num_ratings == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < movie->num_ratings; i++) {
        sum += movie->ratings[i];
    }
    return (float)sum / movie->num_ratings;
}

int main() {
    MovieDatabase db;
    init_database(&db);
    
    add_movie(&db, "Inception");
    add_movie(&db, "The Matrix");
    add_movie(&db, "Interstellar");
    
    rate_movie(&db, "Inception", 0, 5);
    rate_movie(&db, "Inception", 1, 4);
    rate_movie(&db, "The Matrix", 0, 5);
    rate_movie(&db, "Interstellar", 1, 6); // Example of above MAX_RATINGS.
    
    printf("Movies and their ratings:\n");
    display_movie_ratings(&db);
    
    return 0;
}