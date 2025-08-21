//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Movie rating system data structure
typedef struct {
    int id;
    char *title;
    int rating;
} Movie;

// List of movies
Movie movies[] = {
    {1, "The Shawshank Redemption", 9.2},
    {2, "The Godfather", 9.1},
    {3, "The Dark Knight", 9.0},
    {4, "12 Angry Men", 8.9},
    {5, "Schindler's List", 8.9},
    {6, "The Lord of the Rings: The Return of the King", 8.9},
    {7, "Pulp Fiction", 8.9},
    {8, "The Good, the Bad and the Ugly", 8.8},
    {9, "Fight Club", 8.8},
    {10, "Forrest Gump", 8.8}
};

// Number of movies
int num_movies = sizeof(movies) / sizeof(Movie);

// Mutex to protect the shared data
pthread_mutex_t mutex;

// Thread function to calculate the average rating of a movie
void *calculate_average_rating(void *arg) {
    // Get the movie ID
    int id = *(int *)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Calculate the average rating
    int rating = 0;
    for (int i = 0; i < num_movies; i++) {
        if (movies[i].id == id) {
            rating = movies[i].rating;
            break;
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Return the average rating
    return (void *)rating;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread for each movie
    pthread_t threads[num_movies];
    for (int i = 0; i < num_movies; i++) {
        pthread_create(&threads[i], NULL, calculate_average_rating, (void *)&movies[i].id);
    }

    // Join all the threads
    for (int i = 0; i < num_movies; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the average rating of each movie
    for (int i = 0; i < num_movies; i++) {
        printf("%s: %.1f\n", movies[i].title, (float)movies[i].rating / 10);
    }

    return 0;
}