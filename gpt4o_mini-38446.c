//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_MOVIES 10
#define MAX_REVIEWS 100

typedef struct {
    char title[100];
    char genre[50];
    float rating;
    int reviews_count;
    char reviews[MAX_REVIEWS][256];
    pthread_mutex_t lock;
} Movie;

Movie movies[MAX_MOVIES];
int movie_count = 0;

void* add_movie(void* arg) {
    Movie new_movie = *(Movie*)arg;

    pthread_mutex_lock(&new_movie.lock);
    if (movie_count < MAX_MOVIES) {
        movies[movie_count++] = new_movie;
        printf("Added Movie: %s, Genre: %s\n", new_movie.title, new_movie.genre);
    } else {
        printf("Movie list is full! Cannot add: %s\n", new_movie.title);
    }
    pthread_mutex_unlock(&new_movie.lock);
    return NULL;
}

void* add_review(void* arg) {
    Movie* movie = (Movie*)arg;
    
    char review[256];
    printf("Enter review for %s: ", movie->title);
    scanf(" %[^\n]", review);
    
    pthread_mutex_lock(&movie->lock);
    if (movie->reviews_count < MAX_REVIEWS) {
        strcpy(movie->reviews[movie->reviews_count], review);
        movie->reviews_count++;
        printf("Added review for %s: \"%s\"\n", movie->title, review);
    } else {
        printf("Review limit reached for %s!\n", movie->title);
    }
    pthread_mutex_unlock(&movie->lock);
    return NULL;
}

void* calculate_rating(void* arg) {
    Movie* movie = (Movie*)arg;
    
    pthread_mutex_lock(&movie->lock);
    float total_rating = 0.0;
    for (int i = 0; i < movie->reviews_count; i++) {
        total_rating += (float)(rand() % 6);  // Simulating random ratings
    }
    if (movie->reviews_count > 0) {
        movie->rating = total_rating / movie->reviews_count;
        printf("Calculated rating for %s: %.2f\n", movie->title, movie->rating);
    } else {
        printf("No reviews to calculate rating for %s.\n", movie->title);
    }
    pthread_mutex_unlock(&movie->lock);
    return NULL;
}

void* display_movies(void* arg) {
    pthread_mutex_lock(&((Movie*)arg)->lock);
    printf("\n--- Movie List ---\n");
    for (int i = 0; i < movie_count; i++) {
        printf("Title: %s, Genre: %s, Rating: %.2f\n", 
               movies[i].title, movies[i].genre, movies[i].rating);
    }
    pthread_mutex_unlock(&((Movie*)arg)->lock);
    return NULL;
}

int main() {
    srand(time(NULL));
    
    for (int i = 0; i < MAX_MOVIES; i++) {
        pthread_mutex_init(&movies[i].lock, NULL);
    }

    pthread_t threads[100];
    
    Movie movie1 = {"Inception", "Sci-Fi", 0.0, 0, {}, PTHREAD_MUTEX_INITIALIZER};
    Movie movie2 = {"The Dark Knight", "Action", 0.0, 0, {}, PTHREAD_MUTEX_INITIALIZER};

    pthread_create(&threads[0], NULL, add_movie, &movie1);
    pthread_create(&threads[1], NULL, add_movie, &movie2);

    sleep(1);  // Let movies be added

    pthread_create(&threads[2], NULL, add_review, &movies[0]);
    pthread_create(&threads[3], NULL, add_review, &movies[1]);

    sleep(1);  // Let reviews be added

    pthread_create(&threads[4], NULL, calculate_rating, &movies[0]);
    pthread_create(&threads[5], NULL, calculate_rating, &movies[1]);

    sleep(1);  // Let ratings be calculated

    pthread_create(&threads[6], NULL, display_movies, &movies[0]);

    for (int i = 0; i < 7; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_MOVIES; i++) {
        pthread_mutex_destroy(&movies[i].lock);
    }

    return 0;
}