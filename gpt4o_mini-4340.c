//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_STARS 10

typedef struct {
    char name[30];
    int stars;
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Sparkleton");
    planets[0].stars = rand() % MAX_STARS;
    
    strcpy(planets[1].name, "Glittergaze");
    planets[1].stars = rand() % MAX_STARS;
    
    strcpy(planets[2].name, "Shiny Island");
    planets[2].stars = rand() % MAX_STARS;

    strcpy(planets[3].name, "Twinkle Town");
    planets[3].stars = rand() % MAX_STARS;

    strcpy(planets[4].name, "Starlight Sphere");
    planets[4].stars = rand() % MAX_STARS;
}

void explore_planet(Planet *planet) {
    printf("You have arrived at %s!\n", planet->name);
    printf("This planet has %d magical stars to collect!\n", planet->stars);
    
    int stars_collected = rand() % (planet->stars + 1);
    printf("You collected %d stars from %s!\n", stars_collected, planet->name);
    
    planet->stars -= stars_collected;
    printf("Stars left on %s: %d\n\n", planet->name, planet->stars);
}

void encounter_aliens() {
    const char *alien_encounters[] = {
        "An alien greets you with a friendly wave!",
        "Oh no! A mischievous alien steals your snacks!",
        "You discover a wise alien offering you cosmic wisdom!",
        "A group of playful aliens invite you to dance!",
        "An alien challenges you to a star collecting contest!"
    };
    
    int encounter_index = rand() % (sizeof(alien_encounters) / sizeof(alien_encounters[0]));
    printf("%s\n\n", alien_encounters[encounter_index]);
}

void show_planet_list(Planet planets[]) {
    printf("Choose a planet to explore:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s\n", i + 1, planets[i].name);
    }
    printf("Enter the planet number (1-%d) or 0 to exit: ", MAX_PLANETS);
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    initialize_planets(planets);
    
    int choice;
    
    printf("🚀 Welcome to the Great Space Adventure! 🌟\n\n");
    
    do {
        show_planet_list(planets);
        scanf("%d", &choice);

        if (choice < 0 || choice > MAX_PLANETS) {
            printf("🚧 Invalid choice! Please enter a number between 0 and %d.\n\n", MAX_PLANETS);
            continue;
        }
        
        if (choice > 0 && choice <= MAX_PLANETS) {
            explore_planet(&planets[choice - 1]);
            encounter_aliens();
        }

    } while (choice != 0);
    
    printf("🌌 Thank you for joining the Space Adventure! See you next time! 👽\n");
    return 0;
}