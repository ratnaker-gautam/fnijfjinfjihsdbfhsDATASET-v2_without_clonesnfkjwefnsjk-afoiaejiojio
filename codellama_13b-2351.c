//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: complete
/*
 * GPS Navigation Simulation Program
 *
 * This program simulates the navigation of a GPS receiver using a
 * set of predefined locations and a set of predefined navigation
 * instructions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_INSTRUCTIONS 100

/* Structure to store location information */
typedef struct {
    char name[20];
    double latitude;
    double longitude;
} location_t;

/* Structure to store navigation instruction information */
typedef struct {
    char instruction[20];
    double distance;
    double direction;
} instruction_t;

/* Function to calculate the distance between two locations */
double calculate_distance(location_t location1, location_t location2) {
    double R = 6371; // Earth radius in km
    double d_lat = (location2.latitude - location1.latitude) * (M_PI / 180);
    double d_lon = (location2.longitude - location1.longitude) * (M_PI / 180);
    double a = sin(d_lat / 2) * sin(d_lat / 2) +
              cos(location1.latitude * (M_PI / 180)) * cos(location2.latitude * (M_PI / 180)) *
              sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c;
}

/* Function to calculate the direction between two locations */
double calculate_direction(location_t location1, location_t location2) {
    double d_lat = location2.latitude - location1.latitude;
    double d_lon = location2.longitude - location1.longitude;
    double y = sin(d_lon) * cos(location2.latitude * (M_PI / 180));
    double x = cos(location1.latitude * (M_PI / 180)) * sin(location2.latitude * (M_PI / 180)) -
              sin(location1.latitude * (M_PI / 180)) * cos(location2.latitude * (M_PI / 180)) *
              cos(d_lon);
    double direction = atan2(y, x) * (180 / M_PI);
    return direction;
}

/* Function to calculate the next location based on the current location and instruction */
location_t calculate_next_location(location_t current_location, instruction_t instruction) {
    double distance = instruction.distance;
    double direction = instruction.direction;
    double new_latitude = current_location.latitude + (distance / 111.3) * cos(direction * (M_PI / 180));
    double new_longitude = current_location.longitude + (distance / 111.3) * sin(direction * (M_PI / 180));
    location_t new_location = { "", new_latitude, new_longitude };
    return new_location;
}

/* Main function */
int main() {
    /* Initialize locations and instructions */
    location_t locations[MAX_LOCATIONS];
    instruction_t instructions[MAX_INSTRUCTIONS];
    int num_locations = 0;
    int num_instructions = 0;

    /* Read locations and instructions from file */
    FILE *fp = fopen("locations.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char line[100];
    while (fgets(line, 100, fp) != NULL) {
        char *token;
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(locations[num_locations].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        locations[num_locations].latitude = atof(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        locations[num_locations].longitude = atof(token);
        num_locations++;
    }
    fclose(fp);

    fp = fopen("instructions.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    while (fgets(line, 100, fp) != NULL) {
        char *token;
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(instructions[num_instructions].instruction, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        instructions[num_instructions].distance = atof(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        instructions[num_instructions].direction = atof(token);
        num_instructions++;
    }
    fclose(fp);

    /* Simulate navigation */
    location_t current_location = { "START", 0, 0 };
    location_t next_location;
    for (int i = 0; i < num_instructions; i++) {
        next_location = calculate_next_location(current_location, instructions[i]);
        printf("Current location: %s\n", current_location.name);
        printf("Next location: %s\n", next_location.name);
        current_location = next_location;
    }

    return 0;
}