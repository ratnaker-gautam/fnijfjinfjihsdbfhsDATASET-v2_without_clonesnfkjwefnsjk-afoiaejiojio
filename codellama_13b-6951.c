//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
void main() {
  // Declare variables
  int num_planets = 8;
  float distance_from_sun[num_planets];
  float radius[num_planets];
  float orbit_period[num_planets];
  float surface_temp[num_planets];
  float surface_gravity[num_planets];
  float escape_velocity[num_planets];

  // Initialize variables
  for (int i = 0; i < num_planets; i++) {
    distance_from_sun[i] = 0;
    radius[i] = 0;
    orbit_period[i] = 0;
    surface_temp[i] = 0;
    surface_gravity[i] = 0;
    escape_velocity[i] = 0;
  }

  // Set values for Earth
  distance_from_sun[0] = 10;
  radius[0] = 6371;
  orbit_period[0] = 365.25;
  surface_temp[0] = 298;
  surface_gravity[0] = 9.81;
  escape_velocity[0] = 11.2;

  // Set values for Mars
  distance_from_sun[1] = 20;
  radius[1] = 3396;
  orbit_period[1] = 687;
  surface_temp[1] = 217;
  surface_gravity[1] = 3.71;
  escape_velocity[1] = 5.03;

  // Set values for Jupiter
  distance_from_sun[2] = 778;
  radius[2] = 71492;
  orbit_period[2] = 4332.59;
  surface_temp[2] = -145;
  surface_gravity[2] = 24.79;
  escape_velocity[2] = 5.55;

  // Set values for Saturn
  distance_from_sun[3] = 1426;
  radius[3] = 60268;
  orbit_period[3] = 10759.22;
  surface_temp[3] = -178;
  surface_gravity[3] = 9.05;
  escape_velocity[3] = 3.85;

  // Set values for Uranus
  distance_from_sun[4] = 2872;
  radius[4] = 25559;
  orbit_period[4] = 30687.4;
  surface_temp[4] = -224;
  surface_gravity[4] = 8.7;
  escape_velocity[4] = 2.91;

  // Set values for Neptune
  distance_from_sun[5] = 4495;
  radius[5] = 24764;
  orbit_period[5] = 16553.8;
  surface_temp[5] = -234;
  surface_gravity[5] = 11.0;
  escape_velocity[5] = 3.57;

  // Set values for Pluto
  distance_from_sun[6] = 5913;
  radius[6] = 1195;
  orbit_period[6] = 90570;
  surface_temp[6] = -238;
  surface_gravity[6] = 0.6;
  escape_velocity[6] = 2.38;

  // Set values for Moon
  distance_from_sun[7] = 384400;
  radius[7] = 1737;
  orbit_period[7] = 27.32;
  surface_temp[7] = 127;
  surface_gravity[7] = 1.62;
  escape_velocity[7] = 2.36;

  // Print values
  for (int i = 0; i < num_planets; i++) {
    printf("Planet %d:\n", i + 1);
    printf("  Distance from Sun: %f km\n", distance_from_sun[i]);
    printf("  Radius: %f km\n", radius[i]);
    printf("  Orbit Period: %f days\n", orbit_period[i]);
    printf("  Surface Temperature: %f K\n", surface_temp[i]);
    printf("  Surface Gravity: %f m/s^2\n", surface_gravity[i]);
    printf("  Escape Velocity: %f km/s\n", escape_velocity[i]);
    printf("\n");
  }
}