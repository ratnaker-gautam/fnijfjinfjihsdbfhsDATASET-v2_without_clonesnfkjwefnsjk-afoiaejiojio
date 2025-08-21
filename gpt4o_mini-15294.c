//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_USERS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char title[100];
    float ratings[MAX_USERS]; // store ratings for each user
    int rating_count;          // number of ratings given
} Movie;

typedef struct {
    char name[MAX_NAME_LENGTH];
} User;

Movie movies[MAX_MOVIES];
User users[MAX_USERS];
int movie_count = 0, user_count = 0;

void add_movie(char *title) {
    strcpy(movies[movie_count].title, title);
    movies[movie_count].rating_count = 0; 
    movie_count++;
}

void add_user(char *name) {
    strcpy(users[user_count].name, name);
    user_count++;
}

void rate_movie(int movie_index, int user_index, float rating) {
    if (movies[movie_index].rating_count < user_count) {
        movies[movie_index].ratings[user_index] = rating;
        movies[movie_index].rating_count++;
    } else {
        printf("All users have already rated this movie.\n");
    }
}

float calculate_average_rating(int movie_index) {
    float total = 0.0;
    for (int i = 0; i < user_count; i++) {
        total += movies[movie_index].ratings[i];
    }
    return total / movies[movie_index].rating_count;
}

void display_ratings() {
    for (int i = 0; i < movie_count; i++) {
        printf("Movie: %s\n", movies[i].title);
        printf("Ratings by users:\n");
        for (int j = 0; j < user_count; j++) {
            printf("  %s: %.1f\n", users[j].name, movies[i].ratings[j]);
        }
        printf("Average Rating: %.2f\n", calculate_average_rating(i));
        printf("------------------------------------------\n");
    }
}

int main() {
    int choice;
    char movie_title[100], user_name[MAX_NAME_LENGTH];
    float user_rating;

    // Sample movies
    add_movie("Inception");
    add_movie("The Dark Knight");
    add_movie("Interstellar");
    
    // Sample users
    add_user("Alice");
    add_user("Bob");
    add_user("Charlie");

    while (1) {
        printf("\nWelcome to the Movie Rating System\n");
        printf("1. Rate a movie\n");
        printf("2. Display ratings\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                scanf(" %[^\n]", movie_title); // %[^\n] allows for spaces in string
                int movie_index = -1;
                for (int i = 0; i < movie_count; i++) {
                    if (strcmp(movies[i].title, movie_title) == 0) {
                        movie_index = i;
                        break;
                    }
                }
                if (movie_index == -1) {
                    printf("Movie not found!\n");
                    break;
                }
                
                printf("Enter your name: ");
                scanf(" %[^\n]", user_name);
                int user_index = -1;
                for (int i = 0; i < user_count; i++) {
                    if (strcmp(users[i].name, user_name) == 0) {
                        user_index = i;
                        break;
                    }
                }
                if (user_index == -1) {
                    printf("User not found!\n");
                    break;
                }
                
                printf("Enter your rating (0-10): ");
                scanf("%f", &user_rating);
                if(user_rating >= 0 && user_rating <= 10){
                    rate_movie(movie_index, user_index, user_rating);
                } else {
                    printf("Rating must be between 0 and 10.\n");
                }
                break;
            case 2:
                display_ratings();
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}