//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_GENRE_LENGTH 50

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    float rating;
} Movie;

Movie movieDatabase[MAX_MOVIES];
int movieCount = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* addMovie(void* arg) {
    Movie newMovie = *(Movie*)arg;

    pthread_mutex_lock(&mutex);
    if (movieCount < MAX_MOVIES) {
        movieDatabase[movieCount] = newMovie;
        movieCount++;
        printf("Added movie: %s (Genre: %s, Rating: %.1f)\n", newMovie.title, newMovie.genre, newMovie.rating);
    } else {
        printf("Movie database is full!\n");
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* rateMovie(void* arg) {
    char* title = (char*)arg;
    int found = 0;

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < movieCount; i++) {
        if (strcmp(movieDatabase[i].title, title) == 0) {
            found = 1;
            printf("Current rating for '%s': %.1f\n", movieDatabase[i].title, movieDatabase[i].rating);
            printf("Enter new rating for '%s': ", movieDatabase[i].title);
            float newRating;
            scanf("%f", &newRating);
            movieDatabase[i].rating = newRating;
            printf("Updated rating for '%s' to %.1f\n", movieDatabase[i].title, newRating);
            break;
        }
    }
    if (!found) {
        printf("Movie '%s' not found in the database.\n", title);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* displayMovies(void* arg) {
    pthread_mutex_lock(&mutex);
    if (movieCount == 0) {
        printf("No movies in the database.\n");
    } else {
        printf("Movie List:\n");
        for (int i = 0; i < movieCount; i++) {
            printf("Title: %s, Genre: %s, Rating: %.1f\n", movieDatabase[i].title, movieDatabase[i].genre, movieDatabase[i].rating);
        }
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[3];
    Movie movie1 = {"Inception", "Science Fiction", 8.8};
    Movie movie2 = {"The Shawshank Redemption", "Drama", 9.3};
    Movie movie3 = {"The Godfather", "Crime", 9.2};

    pthread_create(&threads[0], NULL, addMovie, (void*)&movie1);
    pthread_create(&threads[1], NULL, addMovie, (void*)&movie2);
    pthread_create(&threads[2], NULL, addMovie, (void*)&movie3);

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    displayMovies(NULL);

    char opt;
    while (1) {
        printf("\nPress 'r' to rate a movie, 'd' to display movies, or 'q' to quit: ");
        scanf(" %c", &opt);
        if (opt == 'r') {
            char title[MAX_TITLE_LENGTH];
            printf("Enter movie title to rate: ");
            scanf(" %[^\n]", title); // Read a line of text
            pthread_t rateThread;
            pthread_create(&rateThread, NULL, rateMovie, (void*)title);
            pthread_join(rateThread, NULL);
        } else if (opt == 'd') {
            pthread_t displayThread;
            pthread_create(&displayThread, NULL, displayMovies, NULL);
            pthread_join(displayThread, NULL);
        } else if (opt == 'q') {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}