//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define INPUT_MAX      256
#define MOVIE_MAX      100
#define GENRE_MAX      10
#define RATING_MAX     5
#define REVIEW_MAX     20

typedef struct {
    char title[INPUT_MAX];
    char genres[GENRE_MAX][INPUT_MAX];
    int num_genres;
    float rating;
    char review[REVIEW_MAX];
} Movie;

int main() {
    srand(time(NULL));

    // Create a database of movies
    Movie movies[MOVIE_MAX];
    int num_movies = 0;

    // Add some movies to the database
    strcpy(movies[num_movies].title, "Blade Runner");
    strcpy(movies[num_movies].genres[0], "Sci-Fi");
    strcpy(movies[num_movies].genres[1], "Neo-Noir");
    movies[num_movies].num_genres = 2;
    movies[num_movies].rating = 4.5;
    strcpy(movies[num_movies].review, "A classic sci-fi film that explores the nature of humanity and the ethics of technology.");
    num_movies++;

    strcpy(movies[num_movies].title, "The Matrix");
    strcpy(movies[num_movies].genres[0], "Sci-Fi");
    strcpy(movies[num_movies].genres[1], "Action");
    movies[num_movies].num_genres = 2;
    movies[num_movies].rating = 4.0;
    strcpy(movies[num_movies].review, "A groundbreaking sci-fi action film that explores the nature of reality and the power of the mind.");
    num_movies++;

    strcpy(movies[num_movies].title, "Akira");
    strcpy(movies[num_movies].genres[0], "Anime");
    strcpy(movies[num_movies].genres[1], "Sci-Fi");
    movies[num_movies].num_genres = 2;
    movies[num_movies].rating = 4.5;
    strcpy(movies[num_movies].review, "A visually stunning and thought-provoking anime film that explores the dangers of unchecked power and the importance of hope.");
    num_movies++;

    // Get the user's input
    char input[INPUT_MAX];
    printf("Enter a movie title or 'quit' to exit: ");
    scanf("%s", input);

    // Loop until the user enters 'quit'
    while (strcmp(input, "quit") != 0) {
        // Find the movie in the database
        int found = 0;
        for (int i = 0; i < num_movies; i++) {
            if (strcmp(movies[i].title, input) == 0) {
                found = 1;

                // Print the movie's information
                printf("Title: %s\n", movies[i].title);
                printf("Genres: ");
                for (int j = 0; j < movies[i].num_genres; j++) {
                    printf("%s ", movies[i].genres[j]);
                }
                printf("\n");
                printf("Rating: %.1f\n", movies[i].rating);
                printf("Review: %s\n", movies[i].review);
                printf("\n");

                break;
            }
        }

        // If the movie was not found, print an error message
        if (!found) {
            printf("Movie not found.\n");
        }

        // Get the user's input
        printf("Enter a movie title or 'quit' to exit: ");
        scanf("%s", input);
    }

    return 0;
}