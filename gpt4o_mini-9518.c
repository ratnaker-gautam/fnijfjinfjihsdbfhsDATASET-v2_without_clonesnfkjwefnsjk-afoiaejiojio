//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LENGTH 100
#define MAX_GENRES 5
#define MAX_RATINGS 5

typedef struct {
    char title[TITLE_LENGTH];
    char genres[MAX_GENRES][20];
    float ratings[MAX_RATINGS];
    int rating_count;
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int movie_count;
} MovieDatabase;

void initializeDatabase(MovieDatabase* db) {
    db->movie_count = 0;
}

void addMovie(MovieDatabase* db) {
    if (db->movie_count >= MAX_MOVIES) {
        printf("Database is full! Cannot add more movies.\n");
        return;
    }

    Movie new_movie;
    printf("Enter movie title: ");
    scanf(" %[^\n]", new_movie.title);

    printf("Enter number of genres: ");
    int genre_count;
    scanf("%d", &genre_count);
    genre_count = (genre_count > MAX_GENRES) ? MAX_GENRES : genre_count;
    for (int i = 0; i < genre_count; i++) {
        printf("Enter genre %d: ", i + 1);
        scanf(" %s", new_movie.genres[i]);
    }

    new_movie.rating_count = 0;
    db->movies[db->movie_count] = new_movie;
    db->movie_count++;
    printf("Movie '%s' added successfully!\n", new_movie.title);
}

void addRating(MovieDatabase* db, int movie_index) {
    if (movie_index < 0 || movie_index >= db->movie_count) {
        printf("Invalid movie index.\n");
        return;
    }

    Movie* movie = &db->movies[movie_index];
    if (movie->rating_count >= MAX_RATINGS) {
        printf("Maximum ratings reached for movie '%s'.\n", movie->title);
        return;
    }

    printf("Enter rating (0 - 5): ");
    float rating;
    scanf("%f", &rating);
    if (rating < 0 || rating > 5) {
        printf("Invalid rating! Ratings should be between 0 and 5.\n");
        return;
    }

    movie->ratings[movie->rating_count] = rating;
    movie->rating_count++;
    printf("Rating added successfully!\n");
}

void displayMovies(const MovieDatabase* db) {
    if (db->movie_count == 0) {
        printf("No movies in the database.\n");
        return;
    }

    for (int i = 0; i < db->movie_count; i++) {
        const Movie* movie = &db->movies[i];
        printf("Movie %d: %s\n", i + 1, movie->title);
        printf("Genres: ");
        for (int j = 0; j < MAX_GENRES && strlen(movie->genres[j]) > 0; j++) {
            printf("%s ", movie->genres[j]);
        }
        printf("\nRatings: ");
        for (int k = 0; k < movie->rating_count; k++) {
            printf("%.1f ", movie->ratings[k]);
        }
        printf("\n\n");
    }
}

void displayAverageRatings(const MovieDatabase* db) {
    if (db->movie_count == 0) {
        printf("No movies to calculate average ratings.\n");
        return;
    }

    for (int i = 0; i < db->movie_count; i++) {
        const Movie* movie = &db->movies[i];
        if (movie->rating_count == 0) {
            printf("Movie '%s' has no ratings yet.\n", movie->title);
            continue;
        }
        
        float sum = 0;
        for (int k = 0; k < movie->rating_count; k++) {
            sum += movie->ratings[k];
        }
        float average = sum / movie->rating_count;
        printf("Average rating for movie '%s': %.2f\n", movie->title, average);
    }
}

int main() {
    MovieDatabase db;
    initializeDatabase(&db);
    int choice;

    while (1) {
        printf("\nMovie Rating System\n");
        printf("1. Add Movie\n");
        printf("2. Add Rating\n");
        printf("3. Display Movies\n");
        printf("4. Display Average Ratings\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(&db);
                break;
            case 2:
                printf("Enter movie index (1 - %d): ", db.movie_count);
                int index;
                scanf("%d", &index);
                addRating(&db, index - 1);
                break;
            case 3:
                displayMovies(&db);
                break;
            case 4:
                displayAverageRatings(&db);
                break;
            case 5:
                printf("Exiting program. Thank you!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}