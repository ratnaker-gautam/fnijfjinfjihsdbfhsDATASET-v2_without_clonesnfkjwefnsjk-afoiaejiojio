//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LENGTH 100
#define REVIEW_LENGTH 500

typedef struct {
    char title[TITLE_LENGTH];
    float rating;
    char review[REVIEW_LENGTH];
} Movie;

void add_movie(Movie movies[], int *count);
void view_movies(const Movie movies[], int count);
void edit_movie(Movie movies[], int count);
void save_movies(const Movie movies[], int count);
void load_movies(Movie movies[], int *count);
void display_menu();

int main() {
    Movie movies[MAX_MOVIES];
    int movie_count = 0;
    int choice = 0;

    load_movies(movies, &movie_count);

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_movie(movies, &movie_count);
                break;
            case 2:
                view_movies(movies, movie_count);
                break;
            case 3:
                edit_movie(movies, movie_count);
                break;
            case 4:
                save_movies(movies, movie_count);
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void display_menu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add Movie\n");
    printf("2. View Movies\n");
    printf("3. Edit Movie\n");
    printf("4. Save Movies\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void add_movie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Movie list is full! Cannot add more movies.\n");
        return;
    }
    
    Movie new_movie;
    
    printf("Enter movie title: ");
    getchar(); // clear newline character from input buffer
    fgets(new_movie.title, TITLE_LENGTH, stdin);
    new_movie.title[strcspn(new_movie.title, "\n")] = 0; // remove newline

    printf("Enter movie rating (0.0 - 10.0): ");
    scanf("%f", &new_movie.rating);

    getchar(); // clear newline character from input buffer
    printf("Enter movie review: ");
    fgets(new_movie.review, REVIEW_LENGTH, stdin);
    new_movie.review[strcspn(new_movie.review, "\n")] = 0; // remove newline

    movies[*count] = new_movie;
    (*count)++;
    printf("Movie added successfully!\n");
}

void view_movies(const Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\n--- Movie List ---\n");
    for (int i = 0; i < count; i++) {
        printf("Movie %d:\n", i + 1);
        printf("Title: %s\n", movies[i].title);
        printf("Rating: %.1f\n", movies[i].rating);
        printf("Review: %s\n", movies[i].review);
        printf("----------------------\n");
    }
}

void edit_movie(Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to edit.\n");
        return;
    }

    int index;
    printf("Enter the movie number to edit (1 - %d): ", count);
    scanf("%d", &index);
    if (index < 1 || index > count) {
        printf("Invalid movie number.\n");
        return;
    }
    
    Movie* movie = &movies[index - 1];

    printf("Editing Movie: %s\n", movie->title);
    printf("Enter new title (leave empty to keep current): ");
    getchar(); // clear newline character
    char new_title[TITLE_LENGTH];
    fgets(new_title, TITLE_LENGTH, stdin);
    new_title[strcspn(new_title, "\n")] = 0; // remove newline
    if (strlen(new_title) > 0) {
        strcpy(movie->title, new_title);
    }

    printf("Enter new rating (0.0 - 10.0, leave empty to keep current): ");
    float new_rating;
    char buffer[10];
    fgets(buffer, sizeof(buffer), stdin);
    if (strlen(buffer) > 0) {
        sscanf(buffer, "%f", &new_rating);
        movie->rating = new_rating;
    }

    printf("Enter new review (leave empty to keep current): ");
    fgets(movie->review, REVIEW_LENGTH, stdin);
    movie->review[strcspn(movie->review, "\n")] = 0; // remove newline

    printf("Movie updated successfully!\n");
}

void save_movies(const Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (!file) {
        printf("Error saving movies!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%.1f|%s\n", movies[i].title, movies[i].rating, movies[i].review);
    }

    fclose(file);
    printf("Movies saved successfully!\n");
}

void load_movies(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (!file) {
        printf("No saved movies found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^|]|%f|%499[^\n]\n", movies[*count].title, &movies[*count].rating, movies[*count].review) == 3) {
        (*count)++;
    }

    fclose(file);
    printf("Movies loaded successfully! Found %d movies.\n", *count);
}