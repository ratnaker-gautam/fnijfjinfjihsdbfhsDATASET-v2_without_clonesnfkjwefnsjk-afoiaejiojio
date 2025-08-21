//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CHARACTERS 10
#define MAX_SCENES 5
#define MAX_THEMES 5
#define MAX_PLOT_POINTS 5

const char *characters[MAX_CHARACTERS] = {
    "Romeo", "Juliet", "Mercutio", "Tybalt", "Benvolio", 
    "The Nurse", "Paris", "Friar Laurence", "Lady Capulet", "Lord Montague"
};

const char *scenes[MAX_SCENES] = {
    "in a moonlit garden", 
    "under the burning balcony", 
    "at the Capulet feast", 
    "in the dark streets of Verona", 
    "within the cloister of the Friar"
};

const char *themes[MAX_THEMES] = {
    "love conquers all",
    "fate and destiny",
    "betrayal of friends",
    "the struggle against societal norms",
    "the pursuit of peace"}
;

const char *plot_points[MAX_PLOT_POINTS] = {
    "the stars foretold a tragic end", 
    "a hidden parchment describing the truth", 
    "a secret prayer that sealed their fate", 
    "the whispers of a ghostly apparition", 
    "a potion that alters reality and time"
};


void generate_conspiracy_theory() {
    int character_indices[2];
    
    // Select two random characters
    character_indices[0] = rand() % MAX_CHARACTERS;
    do {
        character_indices[1] = rand() % MAX_CHARACTERS;
    } while (character_indices[1] == character_indices[0]);

    // Select a random scene, theme, and plot point
    int scene_index = rand() % MAX_SCENES;
    int theme_index = rand() % MAX_THEMES;
    int plot_point_index = rand() % MAX_PLOT_POINTS;

    // Begin the conspiracy theory
    printf("Hark! Attend thine ears to this tragic conspiracy!\n");
    printf("In yon %s, entwined like sacred souls, %s and %s doth dance upon fate's cruel stage!\n",
        scenes[scene_index], characters[character_indices[0]], characters[character_indices[1]]);
    printf("Yet alas, hidden beneath love’s embrace, a dark theme doth arise: %s.\n", themes[theme_index]);
    printf("Hearken to this plot: %s.\n", plot_points[plot_point_index]);
    printf("Thus, their love, a mere charade for the eyes of Verona, masked a deeper truth!\n");
}

int main() {
    srand(time(NULL));

    printf("Thou art about to embark on a journey of cosmic intrigue!\n");
    for (int i = 0; i < 3; i++) {
        generate_conspiracy_theory();
        printf("\n");
    }

    printf("Could it be that this was all preordained, dear reader?\n");
    return 0;
}