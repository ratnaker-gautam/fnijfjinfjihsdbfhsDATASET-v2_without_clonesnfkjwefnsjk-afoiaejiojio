//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10
#define MAX_CHAR 50

struct movie {
    char title[MAX_CHAR];
    float ratings[MAX_RATINGS];
    int num_ratings;
};

struct movie movies[MAX_MOVIES];

void add_rating(char* title, float rating, int index) {
    int i;
    for (i = 0; i < MAX_MOVIES; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            movies[i].ratings[movies[i].num_ratings] = rating;
            movies[i].num_ratings++;
            return;
        }
    }
    printf("Movie not found!\n");
    exit(1);
}

float average_rating(char* title, int index) {
    int i;
    float sum = 0;
    for (i = 0; i < movies[index].num_ratings; i++) {
        sum += movies[index].ratings[i];
    }
    return sum / movies[index].num_ratings;
}

void print_movie(int index) {
    printf("%s\n", movies[index].title);
    printf("Average Rating: %.2f\n", average_rating(movies[index].title, index));
}

int main() {
    char title[MAX_CHAR];
    float rating;
    int choice, index;

    strcpy(movies[0].title, "Inception");
    movies[0].num_ratings = 0;

    strcpy(movies[1].title, "Interstellar");
    movies[1].num_ratings = 0;

    strcpy(movies[2].title, "The Dark Knight");
    movies[2].num_ratings = 0;

    while (1) {
        printf("\nMovie Rating System\n");
        printf("1. Add Rating\n");
        printf("2. Print Average Rating\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                scanf("%s", title);
                printf("Enter rating: ");
                scanf("%f", &rating);

                for (index = 0; index < MAX_MOVIES; index++) {
                    if (strcmp(movies[index].title, title) == 0) {
                        add_rating(title, rating, index);
                        break;
                    }
                }
                break;

            case 2:
                printf("Enter movie title: ");
                scanf("%s", title);
                index = 0;
                for (int i = 0; i < MAX_MOVIES; i++) {
                    if (strcmp(movies[i].title, title) == 0) {
                        print_movie(i);
                        index = 1;
                        break;
                    }
                }
                if (index == 0) {
                    printf("Movie not found!\n");
                }
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}