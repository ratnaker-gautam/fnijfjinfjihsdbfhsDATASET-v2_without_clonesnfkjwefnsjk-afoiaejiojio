//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *title;
    int rating;
    char *genre;
    int year;
    char *director;
} Movie;

void printMovie(Movie *movie)
{
    printf("Title: %s\n", movie->title);
    printf("Rating: %d\n", movie->rating);
    printf("Genre: %s\n", movie->genre);
    printf("Year: %d\n", movie->year);
    printf("Director: %s\n\n", movie->director);
}

void printMovieList(Movie *movies, int numMovies)
{
    for (int i = 0; i < numMovies; i++)
    {
        printMovie(&movies[i]);
    }
}

int main()
{
    Movie movies[] = {
        {
            .title = "The Lord of the Rings: The Fellowship of the Ring",
            .rating = 10,
            .genre = "Fantasy",
            .year = 2001,
            .director = "Peter Jackson",
        },
        {
            .title = "The Lord of the Rings: The Two Towers",
            .rating = 10,
            .genre = "Fantasy",
            .year = 2002,
            .director = "Peter Jackson",
        },
        {
            .title = "The Lord of the Rings: The Return of the King",
            .rating = 10,
            .genre = "Fantasy",
            .year = 2003,
            .director = "Peter Jackson",
        },
        {
            .title = "The Hobbit: An Unexpected Journey",
            .rating = 8,
            .genre = "Fantasy",
            .year = 2012,
            .director = "Peter Jackson",
        },
        {
            .title = "The Hobbit: The Desolation of Smaug",
            .rating = 8,
            .genre = "Fantasy",
            .year = 2013,
            .director = "Peter Jackson",
        },
        {
            .title = "The Hobbit: The Battle of the Five Armies",
            .rating = 7,
            .genre = "Fantasy",
            .year = 2014,
            .director = "Peter Jackson",
        },
    };

    int numMovies = sizeof(movies) / sizeof(movies[0]);

    printMovieList(movies, numMovies);

    return 0;
}