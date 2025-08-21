//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>
#include <time.h>

typedef struct planet {
    char name[20];
    int mass;
    double radius;
    double distance_from_sun;
    double velocity;
    int number_of_moons;
} planet;

typedef struct solar_system {
    planet earth;
    planet mars;
    planet jupiter;
    planet saturn;
    planet uranus;
    planet neptune;
} solar_system;

void print_solar_system(solar_system *solar_system) {
    printf("The Solar System consists of:\n");
    printf("Earth: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->earth.name, solar_system->earth.mass, solar_system->earth.radius, solar_system->earth.distance_from_sun, solar_system->earth.velocity, solar_system->earth.number_of_moons);
    printf("Mars: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->mars.name, solar_system->mars.mass, solar_system->mars.radius, solar_system->mars.distance_from_sun, solar_system->mars.velocity, solar_system->mars.number_of_moons);
    printf("Jupiter: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->jupiter.name, solar_system->jupiter.mass, solar_system->jupiter.radius, solar_system->jupiter.distance_from_sun, solar_system->jupiter.velocity, solar_system->jupiter.number_of_moons);
    printf("Saturn: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->saturn.name, solar_system->saturn.mass, solar_system->saturn.radius, solar_system->saturn.distance_from_sun, solar_system->saturn.velocity, solar_system->saturn.number_of_moons);
    printf("Uranus: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->uranus.name, solar_system->uranus.mass, solar_system->uranus.radius, solar_system->uranus.distance_from_sun, solar_system->uranus.velocity, solar_system->uranus.number_of_moons);
    printf("Neptune: %s, Mass: %d, Radius: %f, Distance from Sun: %f, Velocity: %f, Number of Moons: %d\n", solar_system->neptune.name, solar_system->neptune.mass, solar_system->neptune.radius, solar_system->neptune.distance_from_sun, solar_system->neptune.velocity, solar_system->neptune.number_of_moons);
}

void simulate_solar_system(solar_system *solar_system) {
    printf("Simulating the Solar System...\n");
    sleep(10);
    printf("Simulation Complete!\n");
}

int main() {
    srand(time(NULL));

    solar_system solar_system;
    planet earth;
    planet mars;
    planet jupiter;
    planet saturn;
    planet uranus;
    planet neptune;

    strcpy(earth.name, "Earth");
    earth.mass = 5.972 * pow(10, 24);
    earth.radius = 6371 * pow(10, -6);
    earth.distance_from_sun = 1;
    earth.velocity = 29.8;
    earth.number_of_moons = 1;

    strcpy(mars.name, "Mars");
    mars.mass = 6.39 * pow(10, 23);
    mars.radius = 3.39 * pow(10, -6);
    mars.distance_from_sun = 1.5;
    mars.velocity = 24.07;
    mars.number_of_moons = 2;

    strcpy(jupiter.name, "Jupiter");
    jupiter.mass = 1.9 * pow(10, 27);
    jupiter.radius = 7.149 * pow(10, -5);
    jupiter.distance_from_sun = 5.2;
    jupiter.velocity = 13.07;
    jupiter.number_of_moons = 79;

    strcpy(saturn.name, "Saturn");
    saturn.mass = 5.68 * pow(10, 26);
    saturn.radius = 9.144 * pow(10, -5);
    saturn.distance_from_sun = 9.58;
    saturn.velocity = 9.69;
    saturn.number_of_moons = 82;

    strcpy(uranus.name, "Uranus");
    uranus.mass = 8.68 * pow(10, 25);
    uranus.radius = 2.556 * pow(10, -5);
    uranus.distance_from_sun = 19.18;
    uranus.velocity = 1.3;
    uranus.number_of_moons = 27;

    strcpy(neptune.name, "Neptune");
    neptune.mass = 1.024 * pow(10, 26);
    neptune.radius = 2.45 * pow(10, -5);
    neptune.distance_from_sun = 30.1;
    neptune.velocity = 5.4;
    neptune.number_of_moons = 14;

    solar_system.earth = earth;
    solar_system.mars = mars;
    solar_system.jupiter = jupiter;
    solar_system.saturn = saturn;
    solar_system.uranus = uranus;
    solar_system.neptune = neptune;

    printf("The Solar System consists of:\n");
    print_solar_system(&solar_system);

    simulate_solar_system(&solar_system);

    return 0;
}