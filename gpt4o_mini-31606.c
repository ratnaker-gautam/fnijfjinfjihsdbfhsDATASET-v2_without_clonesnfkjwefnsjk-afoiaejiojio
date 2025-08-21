//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8

// The speed of each planet in 'fart' units per second (for comedic effect)
const float planet_speeds[NUM_PLANETS] = {0.87, 1.15, 1.0, 0.5, 0.3, 2.0, 3.0, 1.7};
const char* planet_names[NUM_PLANETS] = {
    "Mercury",
    "Venus",
    "Earth",
    "Mars",
    "Jupiter",
    "Saturn",
    "Uranus",
    "Neptune"
};

typedef struct {
    const char* name;
    float speed;
    float distance; // in light-years (just because it's funnier)
} Planet;

void initialize_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].name = planet_names[i];
        planets[i].speed = planet_speeds[i];
        planets[i].distance = (i + 1) * 10.0; // Each planet is 10 light-years away from the Sun
    }
}

void print_planet_info(const Planet planets[]) {
    printf("🌌 Welcome to the Galactic Comedy Show! 🌌\n");
    printf("Here are the planets making their rounds:\n");
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf(" – %s: Speed = %.2f fart/s, Distance = %.1f LY\n",
               planets[i].name,
               planets[i].speed,
               planets[i].distance);
    }
}

void simulate_orbit(const Planet planets[]) {
    printf("\n🚀 Simulating Planetary Orbits 🚀\n");
    for (int time = 0; time < 10; ++time) { // Simulate for 10 seconds
        printf("\n[Second %d]: ", time);
        for (int i = 0; i < NUM_PLANETS; ++i) {
            // Simply print whether the planet has moved or not
            printf("%s has zoomed away at %f distance units!\n",
                   planets[i].name,
                   planets[i].speed * time);
        }
        sleep(1);
    }
}

void give_smart_ass_advice() {
    printf("\n💡 Smart-Ass Solar System Advice 💡\n");
    printf("If you ever feel small and insignificant, just remember:\n");
    printf("In a vast universe, planets just drift around, too!\n");
    printf("And hey, even Uranus gets a giggle! 😆\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    print_planet_info(planets);
    simulate_orbit(planets);
    give_smart_ass_advice();
    return 0;
}