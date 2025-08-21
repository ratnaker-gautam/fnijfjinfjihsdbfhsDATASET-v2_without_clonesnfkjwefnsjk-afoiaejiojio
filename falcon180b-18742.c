//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3D;

Vector3D drone_position;
Vector3D target_position;

double distance(Vector3D v1, Vector3D v2) {
    double dx = v1.x - v2.x;
    double dy = v1.y - v2.y;
    double dz = v1.z - v2.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

double angle(Vector3D v1, Vector3D v2) {
    double cosine = (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z) / (sqrt(v1.x * v1.x + v1.y * v1.y + v1.z * v1.z) * sqrt(v2.x * v2.x + v2.y * v2.y + v2.z * v2.z));
    return acos(cosine);
}

void move_drone(double dx, double dy, double dz) {
    drone_position.x += dx;
    drone_position.y += dy;
    drone_position.z += dz;
}

int main() {
    srand(time(NULL));
    drone_position.x = rand() % 1000 - 500;
    drone_position.y = rand() % 1000 - 500;
    drone_position.z = rand() % 1000 - 500;

    target_position.x = rand() % 1000 - 500;
    target_position.y = rand() % 1000 - 500;
    target_position.z = rand() % 1000 - 500;

    double distance_to_target = distance(drone_position, target_position);

    while (distance_to_target > 50) {
        double angle_to_target = angle(drone_position, target_position);
        move_drone(sin(angle_to_target) * 10, sin(angle_to_target + PI / 2) * 10, cos(angle_to_target) * 10);
        distance_to_target = distance(drone_position, target_position);
    }

    printf("Drone reached target position: (%lf, %lf, %lf)\n", drone_position.x, drone_position.y, drone_position.z);

    return 0;
}