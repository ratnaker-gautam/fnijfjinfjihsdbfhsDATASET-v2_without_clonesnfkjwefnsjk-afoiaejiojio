//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Initialize constants.
#define NUM_THREADS 10
#define NUM_MOVIES 100

// Create a mutex to protect the shared data.
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Structure to store movie data.
typedef struct {
    char *title;
    int rating;
} Movie;

// Shared data structure to store all movies.
Movie movies[NUM_MOVIES];

// Function to get a random movie title.
char *get_random_movie_title() {
    char *titles[] = {
        "The Shawshank Redemption", "The Godfather", "The Dark Knight", "12 Angry Men", "Schindler's List",
        "The Lord of the Rings: The Return of the King", "Pulp Fiction", "Forrest Gump", "The Matrix", "Goodfellas",
        "The Silence of the Lambs", "Star Wars: Episode V - The Empire Strikes Back", "The Godfather Part II", "The Dark Knight Rises",
        "The Lord of the Rings: The Fellowship of the Ring", "Inception", "Seven", "Fight Club", "The Lord of the Rings: The Two Towers",
        "The Usual Suspects", "Saving Private Ryan", "The Green Mile", "City of God", "Spirited Away",
        "The Departed", "The Lord of the Rings: The Return of the King", "No Country for Old Men", "WALL-E", "The Prestige",
        "The Intouchables", "Toy Story 3", "The Dark Knight", "Django Unchained", "Interstellar",
        "The Wolf of Wall Street", "The Avengers", "Mad Max: Fury Road", "The Revenant", "Arrival",
        "Moonlight", "The Shape of Water", "Green Book", "Parasite", "Nomadland"
    };

    return titles[rand() % (sizeof(titles) / sizeof(char *))];
}

// Function to get a random movie rating.
int get_random_movie_rating() {
    return rand() % 10;
}

// Function to initialize the shared data structure.
void initialize_shared_data() {
    for (int i = 0; i < NUM_MOVIES; i++) {
        movies[i].title = get_random_movie_title();
        movies[i].rating = get_random_movie_rating();
    }
}

// Function to print the shared data structure.
void print_shared_data() {
    for (int i = 0; i < NUM_MOVIES; i++) {
        printf("%s: %d\n", movies[i].title, movies[i].rating);
    }
}

// Function to rate a movie.
void rate_movie(Movie *movie) {
    // Lock the mutex to protect the shared data.
    pthread_mutex_lock(&mutex);

    int old_rating = movie->rating;
    int new_rating = get_random_movie_rating();

    if (new_rating > old_rating) {
        printf("Movie %s rated up from %d to %d\n", movie->title, old_rating, new_rating);
    } else if (new_rating < old_rating) {
        printf("Movie %s rated down from %d to %d\n", movie->title, old_rating, new_rating);
    } else {
        printf("Movie %s rating unchanged at %d\n", movie->title, new_rating);
    }

    movie->rating = new_rating;

    // Unlock the mutex to release the shared data.
    pthread_mutex_unlock(&mutex);
}

// Thread function.
void *thread_function(void *arg) {
    int i = *(int *)arg;

    // Rate a random movie.
    rate_movie(&movies[i]);

    return NULL;
}

// Main function.
int main() {
    // Initialize the shared data structure.
    initialize_shared_data();

    // Create and start threads.
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &i);
    }

    // Join threads.
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the shared data structure.
    print_shared_data();

    return 0;
}