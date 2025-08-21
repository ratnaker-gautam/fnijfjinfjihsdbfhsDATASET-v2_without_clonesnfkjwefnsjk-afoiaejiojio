//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10

struct movie {
    char title[50];
    int ratings[MAX_RATINGS];
    int total_ratings;
    float avg_rating;
};

void initialize_movie(struct movie *m) {
    m->total_ratings = 0;
    m->avg_rating = 0;
    for(int i = 0; i < MAX_RATINGS; i++) {
        m->ratings[i] = 0;
    }
}

void add_rating(struct movie *m, int rating) {
    m->total_ratings++;
    m->ratings[0] = rating;
    for(int i = 1; i < MAX_RATINGS; i++) {
        m->ratings[i] = m->ratings[i-1];
    }
    m->avg_rating = (float)m->total_ratings/MAX_RATINGS;
}

void display_movie(struct movie *m) {
    printf("Title: %s\n", m->title);
    printf("Total Ratings: %d\n", m->total_ratings);
    printf("Average Rating: %.2f\n", m->avg_rating);
}

int main() {
    struct movie movies[MAX_MOVIES];
    int num_movies, choice, rating;

    // initialize movies
    for(int i = 0; i < MAX_MOVIES; i++) {
        initialize_movie(&movies[i]);
    }

    // get number of movies from user
    printf("Enter number of movies: ");
    scanf("%d", &num_movies);

    // get movie details from user
    for(int i = 0; i < num_movies; i++) {
        printf("Enter movie title: ");
        scanf("%s", movies[i].title);
    }

    // get ratings from user
    while(1) {
        printf("\nSelect an option:\n");
        printf("1. Add rating\n2. Display movie details\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter movie title: ");
                scanf("%s", movies[0].title);
                printf("Enter rating (0-10): ");
                scanf("%d", &rating);
                add_rating(&movies[0], rating);
                break;

            case 2:
                printf("Enter movie title: ");
                scanf("%s", movies[0].title);
                display_movie(&movies[0]);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}