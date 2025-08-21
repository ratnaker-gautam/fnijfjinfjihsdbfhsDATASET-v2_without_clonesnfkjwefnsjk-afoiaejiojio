//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVIES 50
#define MAX_RATINGS 10

struct movie {
    char title[50];
    int rating;
    int num_ratings;
};

struct movie movies[MAX_MOVIES];

void print_movies() {
    printf("Movie Ratings:\n");
    for (int i = 0; i < MAX_MOVIES; i++) {
        if (movies[i].title[0]!= '\0') {
            printf("%d. %s: %d (based on %d ratings)\n", i + 1, movies[i].title, movies[i].rating, movies[i].num_ratings);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_MOVIES; i++) {
        movies[i].title[0] = '\0';
    }

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Add a movie\n");
        printf("2. Rate a movie\n");
        printf("3. Print movie ratings\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                scanf("%s", movies[MAX_MOVIES - 1].title);
                movies[MAX_MOVIES - 1].rating = rand() % 101;
                movies[MAX_MOVIES - 1].num_ratings = 1;
                break;
            case 2:
                printf("Enter movie number: ");
                scanf("%d", &choice);
                if (choice >= 1 && choice <= MAX_MOVIES) {
                    printf("Rate the movie (1-100): ");
                    int rating = rand() % 101;
                    movies[choice - 1].rating += rating;
                    movies[choice - 1].num_ratings++;
                    printf("Movie %s rated %d\n", movies[choice - 1].title, rating);
                } else {
                    printf("Invalid movie number\n");
                }
                break;
            case 3:
                print_movies();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 4);

    return 0;
}