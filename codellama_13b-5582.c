//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: shocked
#include <stdio.h>
    #include <stdlib.h>

    // Define a struct to store movie information
    typedef struct {
        char *title;
        int rating;
    } Movie;

    // Define an array to store movies
    Movie movies[5] = {
        {"The Shawshank Redemption", 9},
        {"The Godfather", 9},
        {"The Godfather: Part II", 9},
        {"The Dark Knight", 8},
        {"12 Angry Men", 8}
    };

    // Define a function to print a movie
    void print_movie(Movie movie) {
        printf("%s (%d/10)\n", movie.title, movie.rating);
    }

    // Define a function to sort movies by rating
    void sort_movies(Movie movies[], int num_movies) {
        for (int i = 0; i < num_movies - 1; i++) {
            for (int j = i + 1; j < num_movies; j++) {
                if (movies[i].rating < movies[j].rating) {
                    Movie temp = movies[i];
                    movies[i] = movies[j];
                    movies[j] = temp;
                }
            }
        }
    }

    // Define a function to get the top 3 movies
    Movie *get_top_movies(Movie movies[], int num_movies) {
        sort_movies(movies, num_movies);
        return movies;
    }

    int main() {
        // Get the top 3 movies
        Movie *top_movies = get_top_movies(movies, 5);

        // Print the top 3 movies
        for (int i = 0; i < 3; i++) {
            print_movie(top_movies[i]);
        }

        return 0;
    }