//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: relaxed
#include <stdio.h>

// Define the rating categories
#define G 0
#define PG 1
#define PG13 2
#define R 3
#define NC17 4

// Define the movie titles
char *movies[] = {
    "The Shawshank Redemption",
    "The Godfather",
    "The Dark Knight",
    "12 Angry Men",
    "Schindler's List",
    "The Lord of the Rings: The Return of the King",
    "Pulp Fiction",
    "Fight Club",
    "The Matrix",
    "Star Wars: Episode V - The Empire Strikes Back"
};

// Define the movie ratings
int ratings[] = {
    G,
    R,
    PG13,
    PG,
    R,
    PG13,
    R,
    R,
    R,
    PG
};

// Print the movie titles and ratings
int main() {
    for (int i = 0; i < 10; i++) {
        printf("%s: ", movies[i]);
        switch (ratings[i]) {
            case G:
                printf("G - General Audiences\n");
                break;
            case PG:
                printf("PG - Parental Guidance Suggested\n");
                break;
            case PG13:
                printf("PG-13 - Parents Strongly Cautioned\n");
                break;
            case R:
                printf("R - Restricted\n");
                break;
            case NC17:
                printf("NC-17 - No One 17 and Under Admitted\n");
                break;
        }
    }

    return 0;
}