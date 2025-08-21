//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: mathematical
#include <stdio.h>
#include <math.h>

int main() {
    // Create an array of movie ratings from 1 to 10.
    int ratings[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Create an array of movie titles.
    char *titles[] = {"The Shawshank Redemption", "The Godfather", "The Dark Knight", "The Godfather Part II", "12 Angry Men", "Schindler's List", "The Lord of the Rings: The Return of the King", "Pulp Fiction", "The Good, the Bad and the Ugly", "The Dark Knight Rises"};

    // Create an array of movie genres.
    char *genres[] = {"Drama", "Crime", "Action", "Crime", "Drama", "Drama", "Adventure", "Crime", "Western", "Action"};

    // Create an array of movie release years.
    int years[] = {1994, 1972, 2008, 1974, 1957, 1993, 2003, 1994, 1966, 2012};

    // Create an array of movie directors.
    char *directors[] = {"Frank Darabont", "Francis Ford Coppola", "Christopher Nolan", "Francis Ford Coppola", "Sidney Lumet", "Steven Spielberg", "Peter Jackson", "Quentin Tarantino", "Sergio Leone", "Christopher Nolan"};

    // Create an array of movie stars.
    char *stars[] = {"Tim Robbins, Morgan Freeman", "Marlon Brando, Al Pacino", "Christian Bale, Heath Ledger", "Al Pacino, Robert Duvall", "Henry Fonda, Lee J. Cobb", "Liam Neeson, Ralph Fiennes", "Elijah Wood, Viggo Mortensen", "John Travolta, Samuel L. Jackson", "Clint Eastwood, Eli Wallach", "Christian Bale, Tom Hardy"};

    // Create a variable to store the total number of movies.
    int num_movies = sizeof(ratings) / sizeof(ratings[0]);

    // Create a variable to store the total number of ratings.
    int total_ratings = 0;

    // Calculate the total number of ratings.
    for (int i = 0; i < num_movies; i++) {
        total_ratings += ratings[i];
    }

    // Calculate the average rating.
    double average_rating = (double)total_ratings / num_movies;

    // Print the average rating.
    printf("Average rating: %.2f\n", average_rating);

    // Create a variable to store the standard deviation of the ratings.
    double std_dev = 0.0;

    // Calculate the standard deviation of the ratings.
    for (int i = 0; i < num_movies; i++) {
        std_dev += pow(ratings[i] - average_rating, 2);
    }
    std_dev = sqrt(std_dev / (num_movies - 1));

    // Print the standard deviation of the ratings.
    printf("Standard deviation: %.2f\n", std_dev);

    // Create a variable to store the median rating.
    double median_rating = 0.0;

    // Calculate the median rating.
    if (num_movies % 2 == 0) {
        median_rating = (ratings[num_movies / 2] + ratings[num_movies / 2 - 1]) / 2.0;
    } else {
        median_rating = ratings[num_movies / 2];
    }

    // Print the median rating.
    printf("Median rating: %.2f\n", median_rating);

    // Create a variable to store the mode rating.
    int mode_rating = 0;

    // Calculate the mode rating.
    int max_count = 0;
    for (int i = 0; i < num_movies; i++) {
        int count = 0;
        for (int j = 0; j < num_movies; j++) {
            if (ratings[i] == ratings[j]) {
                count++;
            }
        }
        if (count > max_count) {
            max_count = count;
            mode_rating = ratings[i];
        }
    }

    // Print the mode rating.
    printf("Mode rating: %d\n", mode_rating);

    // Create a variable to store the range of the ratings.
    int range = ratings[num_movies - 1] - ratings[0];

    // Print the range of the ratings.
    printf("Range: %d\n", range);

    // Create a variable to store the interquartile range of the ratings.
    double iqr = 0.0;

    // Calculate the interquartile range of the ratings.
    if (num_movies % 2 == 0) {
        iqr = (ratings[num_movies / 2 + num_movies / 4] - ratings[num_movies / 2 - num_movies / 4]) / 2.0;
    } else {
        iqr = ratings[num_movies / 2 + num_movies / 4] - ratings[num_movies / 2 - num_movies / 4];
    }

    // Print the interquartile range of the ratings.
    printf("Interquartile range: %.2f\n", iqr);

    return 0;
}