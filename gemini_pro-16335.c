//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the movie rating system
typedef enum {
    G,
    PG,
    PG_13,
    R,
    NC_17
} rating_t;

// Define the movie structure
typedef struct {
    char *title;
    rating_t rating;
} movie_t;

// Create a mutex to protect the shared movie list
pthread_mutex_t movie_list_mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a condition variable to wait for the movie list to be updated
pthread_cond_t movie_list_cond = PTHREAD_COND_INITIALIZER;

// Define the maximum number of movies in the list
#define MAX_MOVIES 100

// Define the movie list
movie_t movie_list[MAX_MOVIES];

// Define the current number of movies in the list
int num_movies = 0;

// Function to add a movie to the list
void add_movie(char *title, rating_t rating) {
    // Lock the mutex to protect the shared movie list
    pthread_mutex_lock(&movie_list_mutex);

    // Add the movie to the list
    movie_list[num_movies].title = title;
    movie_list[num_movies].rating = rating;
    num_movies++;

    // Signal the condition variable to wake up any waiting threads
    pthread_cond_signal(&movie_list_cond);

    // Unlock the mutex
    pthread_mutex_unlock(&movie_list_mutex);
}

// Function to get the rating of a movie
rating_t get_rating(char *title) {
    // Lock the mutex to protect the shared movie list
    pthread_mutex_lock(&movie_list_mutex);

    // Find the movie in the list
    int i;
    for (i = 0; i < num_movies; i++) {
        if (strcmp(movie_list[i].title, title) == 0) {
            // Return the rating of the movie
            return movie_list[i].rating;
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&movie_list_mutex);

    // Return an invalid rating if the movie is not found
    return -1;
}

// Function to print the movie list
void print_movie_list() {
    // Lock the mutex to protect the shared movie list
    pthread_mutex_lock(&movie_list_mutex);

    // Print the movie list
    int i;
    for (i = 0; i < num_movies; i++) {
        printf("%s: %d\n", movie_list[i].title, movie_list[i].rating);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&movie_list_mutex);
}

// Function to run the movie rating system
void *run_movie_rating_system(void *arg) {
    // Get the movie title and rating from the arguments
    char *title = (char *)arg;
    rating_t rating = G;

    // Get the rating of the movie
    rating = get_rating(title);

    // Print the rating of the movie
    printf("%s: %d\n", title, rating);

    return NULL;
}

// Main function
int main() {
    // Add some movies to the list
    add_movie("The Shawshank Redemption", PG_13);
    add_movie("The Godfather", R);
    add_movie("The Dark Knight", PG_13);
    add_movie("12 Angry Men", PG);
    add_movie("Schindler's List", R);

    // Create a thread to run the movie rating system for each movie
    int i;
    pthread_t threads[MAX_MOVIES];
    for (i = 0; i < num_movies; i++) {
        pthread_create(&threads[i], NULL, run_movie_rating_system, (void *)movie_list[i].title);
    }

    // Join all the threads
    for (i = 0; i < num_movies; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the movie list
    print_movie_list();

    return 0;
}