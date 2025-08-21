//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX_DRONES 10
#define MAX_X 100
#define MAX_Y 100
#define MAX_Z 100

typedef struct {
  int id;
  double x;
  double y;
  double z;
} drone;

int main() {
  srand(time(NULL));

  drone drones[MAX_DRONES];
  for (int i = 0; i < MAX_DRONES; i++) {
    drones[i].id = i;
    drones[i].x = rand() % MAX_X;
    drones[i].y = rand() % MAX_Y;
    drones[i].z = rand() % MAX_Z;
  }

  char command;
  int drone_id;
  double distance;
  while (1) {
    printf("Enter command (d for distance, m for move, q to quit): ");
    scanf(" %c", &command);

    switch (command) {
      case 'd':
        printf("Enter drone ID: ");
        scanf("%d", &drone_id);
        if (drone_id < 0 || drone_id >= MAX_DRONES) {
          printf("Invalid drone ID\n");
        } else {
          printf("Enter distance: ");
          scanf("%lf", &distance);
          distance = fabs(distance);
          for (int i = 0; i < MAX_DRONES; i++) {
            if (i != drone_id) {
              double dx = drones[drone_id].x - drones[i].x;
              double dy = drones[drone_id].y - drones[i].y;
              double dz = drones[drone_id].z - drones[i].z;
              double dist = sqrt(dx * dx + dy * dy + dz * dz);
              if (dist < distance) {
                printf("Drone %d is %.2lf units away from drone %d\n", drone_id, dist, i);
              }
            }
          }
        }
        break;

      case 'm':
        printf("Enter drone ID: ");
        scanf("%d", &drone_id);
        if (drone_id < 0 || drone_id >= MAX_DRONES) {
          printf("Invalid drone ID\n");
        } else {
          double dx, dy, dz;
          printf("Enter delta x: ");
          scanf("%lf", &dx);
          printf("Enter delta y: ");
          scanf("%lf", &dy);
          printf("Enter delta z: ");
          scanf("%lf", &dz);
          drones[drone_id].x += dx;
          drones[drone_id].y += dy;
          drones[drone_id].z += dz;
          printf("Drone %d moved to (%.2lf, %.2lf, %.2lf)\n", drone_id, drones[drone_id].x, drones[drone_id].y, drones[drone_id].z);
        }
        break;

      case 'q':
        printf("Goodbye!\n");
        return 0;

      default:
        printf("Invalid command\n");
    }
  }

  return 0;
}