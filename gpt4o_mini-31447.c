//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_REVIEW_LENGTH 500

typedef struct {
    char title[MAX_TITLE_LENGTH];
    int rating; // 1 to 5
    char review[MAX_REVIEW_LENGTH];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieManager;

void initializeMovieManager(MovieManager* manager) {
    manager->count = 0;
}

void addMovie(MovieManager* manager, const char* title, int rating, const char* review) {
    if(manager->count < MAX_MOVIES) {
        strcpy(manager->movies[manager->count].title, title);
        manager->movies[manager->count].rating = rating;
        strcpy(manager->movies[manager->count].review, review);
        manager->count++;
    } else {
        printf("Movie list is full! Cannot add more movies.\n");
    }
}

void displayMovies(const MovieManager* manager) {
    printf("---------- Movie Ratings ----------\n");
    for(int i = 0; i < manager->count; i++) {
        printf("Title: %s\n", manager->movies[i].title);
        printf("Rating: %d/5\n", manager->movies[i].rating);
        printf("Review: %s\n", manager->movies[i].review);
        printf("-----------------------------------\n");
    }
}

void searchMovie(const MovieManager* manager, const char* title) {
    int found = 0;
    for(int i = 0; i < manager->count; i++) {
        if (strcmp(manager->movies[i].title, title) == 0) {
            printf("Found Movie: %s\n", manager->movies[i].title);
            printf("Rating: %d/5\n", manager->movies[i].rating);
            printf("Review: %s\n", manager->movies[i].review);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Movie not found: %s\n", title);
    }
}

void removeMovie(MovieManager* manager, const char* title) {
    for (int i = 0; i < manager->count; i++) {
        if (strcmp(manager->movies[i].title, title) == 0) {
            // Shift movies down to fill gap
            for (int j = i; j < manager->count - 1; j++) {
                manager->movies[j] = manager->movies[j + 1];
            }
            manager->count--;
            printf("Movie removed: %s\n", title);
            return;
        }
    }
    printf("Movie not found: %s\n", title);
}

void displayMenu() {
    printf("---------- Movie Rating System ----------\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Search Movie\n");
    printf("4. Remove Movie\n");
    printf("5. Exit\n");
    printf("------------------------------------------\n");
}

int main() {
    MovieManager manager;
    initializeMovieManager(&manager);
    
    int choice;
    char title[MAX_TITLE_LENGTH];
    int rating;
    char review[MAX_REVIEW_LENGTH];

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character after entering choice

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                
                printf("Enter rating (1-5): ");
                scanf("%d", &rating);
                getchar(); // Consume newline
                
                printf("Enter review: ");
                fgets(review, sizeof(review), stdin);
                review[strcspn(review, "\n")] = 0; // Remove newline
                
                addMovie(&manager, title, rating, review);
                break;

            case 2:
                displayMovies(&manager);
                break;

            case 3:
                printf("Enter movie title to search: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                
                searchMovie(&manager, title);
                break;

            case 4:
                printf("Enter movie title to remove: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                
                removeMovie(&manager, title);
                break;

            case 5:
                printf("Exiting the Movie Rating System. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}