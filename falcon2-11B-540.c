//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

#define EARTH_MASS 5.972e24
#define EARTH_RADIUS 6.371e6
#define EARTH_VELOCITY 29.8
#define JUPITER_MASS 1.898e27
#define JUPITER_RADIUS 69.911
#define JUPITER_VELOCITY 13.04
#define SUN_MASS 1.989e30
#define SUN_RADIUS 6.96e8
#define SUN_VELOCITY 2.02e5

void simulate_solar_system(void){
    printf("Simulating the Solar System\n");

    // Earth
    double earth_distance = EARTH_RADIUS;
    double earth_velocity = EARTH_VELOCITY;

    // Jupiter
    double jupiter_distance = JUPITER_RADIUS;
    double jupiter_velocity = JUPITER_VELOCITY;

    // Sun
    double sun_distance = SUN_RADIUS;
    double sun_velocity = SUN_VELOCITY;

    // Initial positions
    double earth_x = earth_distance * cos(earth_velocity * 2 * M_PI / 365);
    double earth_y = earth_distance * sin(earth_velocity * 2 * M_PI / 365);
    double jupiter_x = jupiter_distance * cos(jupiter_velocity * 2 * M_PI / 4332);
    double jupiter_y = jupiter_distance * sin(jupiter_velocity * 2 * M_PI / 4332);
    double sun_x = sun_distance * cos(sun_velocity * 2 * M_PI / 365);
    double sun_y = sun_distance * sin(sun_velocity * 2 * M_PI / 365);

    // Simulate one day
    for(int i = 0; i < 24; i++){
        // Update positions
        earth_x = earth_x + earth_velocity * cos(earth_velocity * 2 * M_PI / 365);
        earth_y = earth_y + earth_velocity * sin(earth_velocity * 2 * M_PI / 365);
        jupiter_x = jupiter_x + jupiter_velocity * cos(jupiter_velocity * 2 * M_PI / 4332);
        jupiter_y = jupiter_y + jupiter_velocity * sin(jupiter_velocity * 2 * M_PI / 4332);
        sun_x = sun_x + sun_velocity * cos(sun_velocity * 2 * M_PI / 365);
        sun_y = sun_y + sun_velocity * sin(sun_velocity * 2 * M_PI / 365);

        // Print positions
        printf("Day %d: ", i+1);
        printf("Earth: (%f, %f)\n", earth_x, earth_y);
        printf("Jupiter: (%f, %f)\n", jupiter_x, jupiter_y);
        printf("Sun: (%f, %f)\n", sun_x, sun_y);
    }
}

int main(){
    simulate_solar_system();
    return 0;
}