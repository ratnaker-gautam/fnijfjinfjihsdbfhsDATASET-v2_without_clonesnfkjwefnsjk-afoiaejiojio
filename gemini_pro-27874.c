//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for protecting the movie ratings
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Movie rating structure
struct movie_rating {
    char *title;
    int rating;
};

// Thread function to calculate the average rating of a movie
void *calc_avg_rating(void *arg) {
    // Get the movie rating from the argument
    struct movie_rating *movie_rating = (struct movie_rating *)arg;

    // Calculate the average rating
    int total_rating = 0;
    for (int i = 0; i < 10; i++) {
        total_rating += movie_rating->rating;
    }
    int avg_rating = total_rating / 10;

    // Lock the mutex to protect the movie ratings
    pthread_mutex_lock(&mutex);

    // Print the movie title and the average rating
    printf("%s: %d\n", movie_rating->title, avg_rating);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Create an array of movie ratings
    struct movie_rating movies[] = {
        {"The Shawshank Redemption", 9},
        {"The Godfather", 9},
        {"The Dark Knight", 9},
        {"12 Angry Men", 9},
        {"Schindler's List", 9},
        {"The Lord of the Rings: The Return of the King", 9},
        {"Pulp Fiction", 9},
        {"Forrest Gump", 8},
        {"The Matrix", 8},
        {"Fight Club", 8}
    };

    // Create a thread pool
    pthread_t threads[10];

    // Create a thread for each movie rating
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, calc_avg_rating, &movies[i]);
    }

    // Join all the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}