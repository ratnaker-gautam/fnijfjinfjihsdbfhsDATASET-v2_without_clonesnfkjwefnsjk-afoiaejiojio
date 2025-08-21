//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: invasive
#include <stdio.h>
#include <stdbool.h>

enum movie_rating {
    G,
    PG,
    PG13,
    R,
    NC17
};

struct movie {
    char *title;
    enum movie_rating rating;
};

void print_movie_rating(struct movie *movie) {
    switch (movie->rating) {
    case G:
        printf("G - General Audiences");
        break;
    case PG:
        printf("PG - Parental Guidance Suggested");
        break;
    case PG13:
        printf("PG-13 - Parents Strongly Cautioned");
        break;
    case R:
        printf("R - Restricted");
        break;
    case NC17:
        printf("NC-17 - No One 17 and Under Admitted");
        break;
    default:
        printf("Invalid rating");
        break;
    }
}

int main() {
    struct movie movies[] = {
        {"The Shawshank Redemption", G},
        {"The Godfather", R},
        {"The Dark Knight", PG13},
        {"Schindler's List", R},
        {"Pulp Fiction", R},
        {"The Lord of the Rings: The Return of the King", PG13},
        {"The Matrix", R},
        {"Fight Club", R},
        {"The Silence of the Lambs", R},
        {"The Departed", R}
    };

    for (int i = 0; i < 10; i++) {
        printf("%s: ", movies[i].title);
        print_movie_rating(&movies[i]);
        printf("\n");
    }

    return 0;
}