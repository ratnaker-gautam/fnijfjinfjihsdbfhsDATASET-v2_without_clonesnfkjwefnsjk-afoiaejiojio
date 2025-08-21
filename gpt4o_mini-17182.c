//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_GENRE_LENGTH 20
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int rating; // From 1 to 10
} Movie;

Movie movieDatabase[MAX_MOVIES];
int movieCount = 0;

void addMovie(const char* name, const char* genre, int rating) {
    if(movieCount < MAX_MOVIES) {
        strncpy(movieDatabase[movieCount].name, name, MAX_NAME_LENGTH);
        strncpy(movieDatabase[movieCount].genre, genre, MAX_GENRE_LENGTH);
        movieDatabase[movieCount].rating = rating;
        movieCount++;
    } else {
        printf("Movie database is full!\n");
    }
}

void displayMovies() {
    printf("\nCurrent Movie Database:\n");
    for(int i = 0; i < movieCount; i++) {
        printf("Movie: %s | Genre: %s | Rating: %d\n",
               movieDatabase[i].name, movieDatabase[i].genre, movieDatabase[i].rating);
    }
}

void recommendMovies(const char* preferredGenre, int minimumRating) {
    printf("\nRecommended Movies for Genre '%s' with Rating >= %d:\n", preferredGenre, minimumRating);
    int found = 0;
    
    for(int i = 0; i < movieCount; i++) {
        if(strcmp(movieDatabase[i].genre, preferredGenre) == 0 && movieDatabase[i].rating >= minimumRating) {
            printf("- %s (Rating: %d)\n", movieDatabase[i].name, movieDatabase[i].rating);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No movies found in this category with the specified rating.\n");
    }
}

int main() {
    addMovie("Inception", "Sci-Fi", 9);
    addMovie("The Dark Knight", "Action", 10);
    addMovie("Interstellar", "Sci-Fi", 8);
    addMovie("Avatar", "Fantasy", 7);
    addMovie("Toy Story", "Animation", 8);
    addMovie("The Godfather", "Drama", 10);
    addMovie("Pulp Fiction", "Crime", 8);
    addMovie("Jurassic Park", "Sci-Fi", 7);
    
    displayMovies();
    
    char userGenre[MAX_GENRE_LENGTH];
    int userRating;

    printf("\nEnter your preferred genre: ");
    fgets(userGenre, sizeof(userGenre), stdin);
    userGenre[strcspn(userGenre, "\n")] = 0; // Remove newline character

    printf("Enter minimum rating (1-10): ");
    scanf("%d", &userRating);

    if(userRating < 1 || userRating > 10) {
        printf("Invalid rating. Please enter a number between 1 and 10.\n");
        return 1; // Exit with an error
    }

    recommendMovies(userGenre, userRating);

    return 0;
}