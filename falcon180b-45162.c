//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define NUM_CITIES 10
#define NUM_ROADS 15
#define MAX_DISTANCE 100

int num_cities;
int num_roads;
int distance_matrix[NUM_CITIES][NUM_CITIES];
int road_matrix[NUM_CITIES][NUM_CITIES];

void generate_distance_matrix() {
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            if (i == j) {
                distance_matrix[i][j] = 0;
            } else {
                distance_matrix[i][j] = rand() % MAX_DISTANCE + 1;
            }
        }
    }
}

void generate_road_matrix() {
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            if (distance_matrix[i][j] > 0) {
                road_matrix[i][j] = 1;
            } else {
                road_matrix[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    num_cities = NUM_CITIES;
    num_roads = NUM_ROADS;
    generate_distance_matrix();
    generate_road_matrix();
    int shortest_distance = MAX_DISTANCE;
    int shortest_road = 0;
    int num_shortest_roads = 0;
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_cities; j++) {
            if (road_matrix[i][j] == 1 && distance_matrix[i][j] < shortest_distance) {
                shortest_distance = distance_matrix[i][j];
                shortest_road = i * num_cities + j;
                num_shortest_roads = 1;
            } else if (road_matrix[i][j] == 1 && distance_matrix[i][j] == shortest_distance) {
                num_shortest_roads++;
            }
        }
    }
    printf("The shortest road is %d with a distance of %d\n", shortest_road, shortest_distance);
    printf("There are %d roads with this distance\n", num_shortest_roads);
    return 0;
}