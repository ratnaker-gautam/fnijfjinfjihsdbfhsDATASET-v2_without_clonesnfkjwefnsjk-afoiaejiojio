//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: unmistakable
#include <stdio.h>

typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} Rating;

char *ratingToStr(Rating rating) {
    switch (rating) {
        case G:
            return "G";
        case PG:
            return "PG";
        case PG13:
            return "PG-13";
        case R:
            return "R";
        case NC17:
            return "NC-17";
        default:
            return "Unknown";
    }
}

Rating strToRating(const char *str) {
    if (strcmp(str, "G") == 0) {
        return G;
    } else if (strcmp(str, "PG") == 0) {
        return PG;
    } else if (strcmp(str, "PG-13") == 0) {
        return PG13;
    } else if (strcmp(str, "R") == 0) {
        return R;
    } else if (strcmp(str, "NC-17") == 0) {
        return NC17;
    } else {
        return -1;
    }
}

int main() {
    Rating rating = PG13;
    printf("The rating is %s\n", ratingToStr(rating));

    const char *str = "R";
    rating = strToRating(str);
    printf("The rating is %s\n", ratingToStr(rating));

    return 0;
}