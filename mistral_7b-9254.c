//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_MOVIES 50
#define MAX_RATING 10

typedef struct {
    char title[50];
    int rating;
} Movie;

void readMovies(Movie movies[MAX_MOVIES]);
void displayMenu();
void rateMovie(Movie *movie);
void saveMovies(const Movie movies[MAX_MOVIES]);

int main() {
    Movie movies[MAX_MOVIES];
    int choice;

    readMovies(movies);
    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < 50; i++) {
                    if (movies[i].rating == -1) {
                        rateMovie(&movies[i]);
                        break;
                    }
                }
                break;
            case 2:
                for (int i = 0; i < 50; i++) {
                    if (movies[i].rating != -1) {
                        printf("%s - %d\n", movies[i].title, movies[i].rating);
                    }
                }
                break;
            case 3:
                saveMovies(movies);
                printf("Movies saved successfully.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (1);

    return 0;
}

void readMovies(Movie movies[MAX_MOVIES]) {
    for (int i = 0; i < MAX_MOVIES; i++) {
        movies[i].rating = -1;
    }
}

void displayMenu() {
    printf("\n1. Rate a movie\n2. Display movies and ratings\n3. Save and exit\n");
}

void rateMovie(Movie *movie) {
    printf("Enter movie title: ");
    scanf("%s", movie->title);
    printf("Enter movie rating (1-10): ");
    scanf("%d", &movie->rating);
}

void saveMovies(const Movie movies[MAX_MOVIES]) {
    FILE *fp;
    fp = fopen("movies.dat", "wb");

    for (int i = 0; i < MAX_MOVIES; i++) {
        if (movies[i].rating != -1) {
            fwrite(&movies[i], sizeof(Movie), 1, fp);
        }
    }

    fclose(fp);
}