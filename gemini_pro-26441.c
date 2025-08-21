//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char *name;
    int age;
} Person;

typedef struct {
    int id;
    char *name;
    int population;
} City;

typedef struct {
    int id;
    char *name;
    int year_of_birth;
} Movie;

typedef struct {
    int person_id;
    int city_id;
    int movie_id;
} Relation;

int main() {
    // Create a database of persons, cities, movies, and relations
    Person persons[] = {
        { 1, "John Doe", 20 },
        { 2, "Jane Doe", 21 },
        { 3, "Peter Parker", 22 },
        { 4, "Mary Jane Watson", 23 },
    };
    City cities[] = {
        { 1, "New York City", 8000000 },
        { 2, "Los Angeles", 4000000 },
        { 3, "Chicago", 3000000 },
        { 4, "Houston", 2000000 },
    };
    Movie movies[] = {
        { 1, "The Shawshank Redemption", 1994 },
        { 2, "The Godfather", 1972 },
        { 3, "The Dark Knight", 2008 },
        { 4, "12 Angry Men", 1957 },
    };
    Relation relations[] = {
        { 1, 1, 1 },
        { 2, 1, 2 },
        { 3, 2, 3 },
        { 4, 2, 4 },
        { 5, 3, 1 },
        { 6, 3, 2 },
        { 7, 4, 3 },
        { 8, 4, 4 },
    };

    // Print the database
    printf("Persons:\n");
    for (int i = 0; i < sizeof(persons) / sizeof(persons[0]); i++) {
        printf("%d %s %d\n", persons[i].id, persons[i].name, persons[i].age);
    }
    printf("\nCities:\n");
    for (int i = 0; i < sizeof(cities) / sizeof(cities[0]); i++) {
        printf("%d %s %d\n", cities[i].id, cities[i].name, cities[i].population);
    }
    printf("\nMovies:\n");
    for (int i = 0; i < sizeof(movies) / sizeof(movies[0]); i++) {
        printf("%d %s %d\n", movies[i].id, movies[i].name, movies[i].year_of_birth);
    }
    printf("\nRelations:\n");
    for (int i = 0; i < sizeof(relations) / sizeof(relations[0]); i++) {
        printf("%d %d %d\n", relations[i].person_id, relations[i].city_id, relations[i].movie_id);
    }

    // Free the memory allocated for the database
    for (int i = 0; i < sizeof(persons) / sizeof(persons[0]); i++) {
        free(persons[i].name);
    }
    for (int i = 0; i < sizeof(cities) / sizeof(cities[0]); i++) {
        free(cities[i].name);
    }
    for (int i = 0; i < sizeof(movies) / sizeof(movies[0]); i++) {
        free(movies[i].name);
    }

    return 0;
}