//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#define SOUTH 0
#define NORTH 1
#define EAST 2
#define WEST 3

struct Vehicle {
    int direction;
    int speed;
    int position;
};

struct Intersection {
    int num_vehicles[4];
    struct Vehicle vehicles[4][100];
    int priority;
};

struct City {
    int num_intersections;
    struct Intersection intersections[100];
};

void initialize_city(struct City* city) {
    city->num_intersections = 4;
    for (int i = 0; i < city->num_intersections; i++) {
        for (int j = 0; j < 4; j++) {
            city->intersections[i].num_vehicles[j] = 0;
        }
        city->intersections[i].priority = i;
    }
}

void add_vehicle(struct City* city, int intersection_index, int direction, int speed, int position) {
    struct Intersection* intersection = &city->intersections[intersection_index];
    intersection->vehicles[direction][intersection->num_vehicles[direction]] = (struct Vehicle){direction, speed, position};
    intersection->num_vehicles[direction]++;
}

void move_vehicles(struct City* city) {
    for (int i = 0; i < city->num_intersections; i++) {
        struct Intersection* intersection = &city->intersections[i];
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < intersection->num_vehicles[j]; k++) {
                struct Vehicle* vehicle = &intersection->vehicles[j][k];
                vehicle->position += vehicle->speed;
                if (vehicle->position >= 100) {
                    intersection->num_vehicles[j]--;
                    for (int l = k; l < intersection->num_vehicles[j]; l++) {
                        intersection->vehicles[j][l] = intersection->vehicles[j][l + 1];
                    }
                    k--;
                }
            }
        }
    }
}

int main() {
    struct City city;
    initialize_city(&city);
    add_vehicle(&city, 0, SOUTH, 10, 0);
    add_vehicle(&city, 0, NORTH, 15, 0);
    add_vehicle(&city, 0, EAST, 20, 0);
    add_vehicle(&city, 0, WEST, 25, 0);
    move_vehicles(&city);
    return 0;
}