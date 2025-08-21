//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int z;
} Point3D;

int main(int argc, char **argv) {
    // Initialize random number generator
    srand(time(NULL));

    // Create elevator object
    Point3D elevator = {0, 0, 0};

    // Create floors
    Point3D floor1 = {1, 0, 0};
    Point3D floor2 = {2, 0, 0};
    Point3D floor3 = {3, 0, 0};
    Point3D floor4 = {4, 0, 0};
    Point3D floor5 = {5, 0, 0};

    // Set elevator position
    elevator.x = 2;
    elevator.y = 0;
    elevator.z = 0;

    // Set floor positions
    floor1.x = 0;
    floor1.y = 0;
    floor1.z = 0;
    floor2.x = 0;
    floor2.y = 1;
    floor2.z = 0;
    floor3.x = 0;
    floor3.y = 2;
    floor3.z = 0;
    floor4.x = 0;
    floor4.y = 3;
    floor4.z = 0;
    floor5.x = 0;
    floor5.y = 4;
    floor5.z = 0;

    // Print initial elevator position
    printf("Initial elevator position: (%d, %d, %d)\n", elevator.x, elevator.y, elevator.z);

    // Print initial floor positions
    printf("Initial floor positions:\n");
    printf("  Floor 1: (%d, %d, %d)\n", floor1.x, floor1.y, floor1.z);
    printf("  Floor 2: (%d, %d, %d)\n", floor2.x, floor2.y, floor2.z);
    printf("  Floor 3: (%d, %d, %d)\n", floor3.x, floor3.y, floor3.z);
    printf("  Floor 4: (%d, %d, %d)\n", floor4.x, floor4.y, floor4.z);
    printf("  Floor 5: (%d, %d, %d)\n", floor5.x, floor5.y, floor5.z);

    // Loop until elevator reaches desired floor
    while (elevator.x!= floor1.x || elevator.y!= floor1.y || elevator.z!= floor1.z) {
        // Move elevator up or down
        if (elevator.x < floor1.x) {
            elevator.x += 1;
        } else if (elevator.x > floor1.x) {
            elevator.x -= 1;
        }
        if (elevator.y < floor1.y) {
            elevator.y += 1;
        } else if (elevator.y > floor1.y) {
            elevator.y -= 1;
        }
        if (elevator.z < floor1.z) {
            elevator.z += 1;
        } else if (elevator.z > floor1.z) {
            elevator.z -= 1;
        }

        // Print elevator position
        printf("Elevator position: (%d, %d, %d)\n", elevator.x, elevator.y, elevator.z);

        // Print floor positions
        printf("Floor positions:\n");
        printf("  Floor 1: (%d, %d, %d)\n", floor1.x, floor1.y, floor1.z);
        printf("  Floor 2: (%d, %d, %d)\n", floor2.x, floor2.y, floor2.z);
        printf("  Floor 3: (%d, %d, %d)\n", floor3.x, floor3.y, floor3.z);
        printf("  Floor 4: (%d, %d, %d)\n", floor4.x, floor4.y, floor4.z);
        printf("  Floor 5: (%d, %d, %d)\n", floor5.x, floor5.y, floor5.z);

        // Check if elevator has reached floor 1
        if (elevator.x == floor1.x && elevator.y == floor1.y && elevator.z == floor1.z) {
            break;
        }
    }

    // Print final elevator position
    printf("Final elevator position: (%d, %d, %d)\n", elevator.x, elevator.y, elevator.z);

    // Print final floor positions
    printf("Final floor positions:\n");
    printf("  Floor 1: (%d, %d, %d)\n", floor1.x, floor1.y, floor1.z);
    printf("  Floor 2: (%d, %d, %d)\n", floor2.x, floor2.y, floor2.z);
    printf("  Floor 3: (%d, %d, %d)\n", floor3.x, floor3.y, floor3.z);
    printf("  Floor 4: (%d, %d, %d)\n", floor4.x, floor4.y, floor4.z);
    printf("  Floor 5: (%d, %d, %d)\n", floor5.x, floor5.y, floor5.z);

    return 0;
}