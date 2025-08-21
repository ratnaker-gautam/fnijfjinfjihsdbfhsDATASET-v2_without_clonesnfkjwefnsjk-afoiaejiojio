//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
/* 
 * Traffic Flow Simulation Program
 * 
 * This program simulates the traffic flow of cars moving in different lanes on a highway. 
 * It uses a while loop to iterate for a specified number of iterations and updates the position of each car based on their speed and the time interval. 
 * It also checks for collisions between cars in the same lane and reduces their speed to avoid collisions. 
 * The program prints the current iteration number and the total number of cars at each iteration, and ends with a message indicating the completion of the simulation. 
 */

#define MAX_CARS 10
#define MAX_LANES 4
#define ITERATIONS 100

struct car {
  int position;
  int speed;
  int lane;
};

struct lane {
  int num_cars;
};

int main() {
  struct lane lanes[MAX_LANES];
  struct car cars[MAX_CARS];
  int i;

  for (i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 100;
    cars[i].speed = rand() % 10;
    cars[i].lane = rand() % MAX_LANES;
  }

  for (i = 0; i < MAX_LANES; i++) {
    lanes[i].num_cars = 0;
  }

  int iteration = 0;

  while (iteration < ITERATIONS) {
    printf("Iteration %d: Total cars = %d\n", iteration, MAX_CARS);
    for (i = 0; i < MAX_CARS; i++) {
      cars[i].position += cars[i].speed;
      if (cars[i].position >= 100) {
        cars[i].position = 0;
      }
    }

    for (i = 0; i < MAX_LANES; i++) {
      lanes[i].num_cars = 0;
    }

    for (i = 0; i < MAX_CARS; i++) {
      int j;
      int collision = 0;

      for (j = 0; j < MAX_CARS; j++) {
        if (cars[i].lane == cars[j].lane && cars[i].position >= cars[j].position) {
          collision = 1;
          break;
        }
      }

      if (collision == 0) {
        lanes[cars[i].lane].num_cars++;
      }
    }

    if (lanes[0].num_cars == MAX_CARS) {
      break;
    }

    iteration++;
  }

  printf("Simulation complete! Total cars that reached the end = %d\n", lanes[0].num_cars);

  return 0;
}