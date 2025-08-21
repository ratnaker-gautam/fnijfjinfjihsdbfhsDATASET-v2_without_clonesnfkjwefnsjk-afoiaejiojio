//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_SIZE 50
#define POEM_LIMIT 10

typedef struct {
    char name[NAME_SIZE];
    char poem[POEM_LIMIT][200];
    int poem_count;
} Poet;

void create_poet(Poet *poet, const char *name) {
    strncpy(poet->name, name, NAME_SIZE);
    poet->poem_count = 0;
}

void add_poem(Poet *poet, const char *verse) {
    if (poet->poem_count < POEM_LIMIT) {
        strncpy(poet->poem[poet->poem_count], verse, 200);
        poet->poem_count++;
    } else {
        printf("The poet's heart is full, cannot store more verses.\n");
    }
}

void display_poet(const Poet *poet) {
    printf("Behold! The Poet: %s\n", poet->name);
    printf("--- The collection of verses ---\n");
    for (int i = 0; i < poet->poem_count; i++) {
        printf("%d: %s\n", i + 1, poet->poem[i]);
    }
    printf("--------------------------------\n");
}

void romantic_night() {
    time_t t;
    srand((unsigned) time(&t)); // Seeding for randomness

    char *verses[] = {
        "With every moonlit dance, my heart sings.",
        "Your laughter illuminates the darkest abyss.",
        "Wrapped in your embrace, I am but a whisper of bliss.",
        "The stars conspire to etch our names in the sky.",
        "Oh sweet darling, together we can fly.",
        "In a garden of dreams, where love's fragrance lies.",
        "Your touch, a melody, that makes time sigh.",
        "Hearts entwined, like vines in the summer breeze.",
        "We'll write our story, as a lover's symphony.",
        "Through storms and rain, our love remains the key."
    };

    Poet my_poet;
    create_poet(&my_poet, "Enchanting Bard");

    for (int i = 0; i < 5; i++) {
        add_poem(&my_poet, verses[rand() % 10]);
    }
    
    display_poet(&my_poet);
    
    printf("Prepare for a romantic evening filled with poetry!\n");
    for (int i = 1; i <= 3; i++) {
        printf("Gathering petals for your charming crown... (%d)\n", i);
        // Simulating a short wait for dramatic effect
        for (volatile int j = 0; j < 100000000; j++);
    }
    
    printf("A surprise awaits with each turn of the candle...\n");
}

int main() {
    printf("Welcome to the evening of romance.\n");
    romantic_night();
    printf("May love guide your heart!\n");
    return 0;
}