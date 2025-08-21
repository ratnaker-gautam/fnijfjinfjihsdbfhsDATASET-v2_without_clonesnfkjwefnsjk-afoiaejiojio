//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double lat;
    double lon;
} coord_t;

typedef struct {
    char *name;
    coord_t coord;
} place_t;

typedef struct {
    place_t *places;
    int num_places;
} map_t;

map_t *create_map() {
    map_t *map = malloc(sizeof(map_t));
    map->places = malloc(sizeof(place_t) * 10);
    map->num_places = 10;

    place_t *place;

    place = &map->places[0];
    place->name = "Home";
    place->coord.lat = 37.38;
    place->coord.lon = -122.08;

    place = &map->places[1];
    place->name = "Work";
    place->coord.lat = 37.48;
    place->coord.lon = -122.44;

    place = &map->places[2];
    place->name = "School";
    place->coord.lat = 37.87;
    place->coord.lon = -122.25;

    place = &map->places[3];
    place->name = "Park";
    place->coord.lat = 37.77;
    place->coord.lon = -122.49;

    place = &map->places[4];
    place->name = "Mall";
    place->coord.lat = 37.56;
    place->coord.lon = -122.05;

    place = &map->places[5];
    place->name = "Hospital";
    place->coord.lat = 37.33;
    place->coord.lon = -121.89;

    place = &map->places[6];
    place->name = "Bank";
    place->coord.lat = 37.29;
    place->coord.lon = -122.03;

    place = &map->places[7];
    place->name = "Restaurant";
    place->coord.lat = 37.42;
    place->coord.lon = -122.10;

    place = &map->places[8];
    place->name = "Gas station";
    place->coord.lat = 37.61;
    place->coord.lon = -122.37;

    place = &map->places[9];
    place->name = "Movie theater";
    place->coord.lat = 37.50;
    place->coord.lon = -122.20;

    return map;
}

void destroy_map(map_t *map) {
    free(map->places);
    free(map);
}

coord_t get_current_location() {
    coord_t coord;

    // Simulate getting the current location from a GPS device
    coord.lat = 37.38;
    coord.lon = -122.08;

    return coord;
}

place_t *find_nearest_place(map_t *map, coord_t coord) {
    int i;
    double min_distance;
    place_t *nearest_place;

    min_distance = -1;
    nearest_place = NULL;

    for (i = 0; i < map->num_places; i++) {
        place_t *place = &map->places[i];
        double distance = sqrt(pow(place->coord.lat - coord.lat, 2) + pow(place->coord.lon - coord.lon, 2));

        if (distance < min_distance || min_distance == -1) {
            min_distance = distance;
            nearest_place = place;
        }
    }

    return nearest_place;
}

int main() {
    map_t *map = create_map();
    coord_t current_location = get_current_location();
    place_t *nearest_place = find_nearest_place(map, current_location);

    printf("Your current location is: %.6f, %.6f\n", current_location.lat, current_location.lon);
    printf("The nearest place is: %s (%.6f, %.6f)\n", nearest_place->name, nearest_place->coord.lat, nearest_place->coord.lon);

    destroy_map(map);

    return 0;
}