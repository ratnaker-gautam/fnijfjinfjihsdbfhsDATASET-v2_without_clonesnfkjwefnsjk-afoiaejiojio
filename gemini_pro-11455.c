//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  int traffic_light_states[3] = {0, 0, 0};
  int time_passed = 0;
  int is_daytime = 1;
  int car_count[3] = {0, 0, 0};  
  int direction_counts[3] = {0, 0, 0};
  char direction_names[3][10] = {"North", "East", "South"};
  int car_arrival_timer = 0;
  int car_arrival_rate = 1;
  int car_departure_timer = 0;
  int car_departure_rate = 1;
  int total_cars = 0;
  int total_cars_departed = 0;
  int total_time_spent_waiting = 0;
  int average_time_spent_waiting = 0;
  int max_time_spent_waiting = 0;
  int min_time_spent_waiting = 0;
  int simulation_time = 1000;  

  srand(time(NULL));
  
  printf("  Time  |  State  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  |  Cars  \n");
  printf("-------|---------|--------|--------|--------|--------|--------|--------|--------|--------|--------|--------\n");
  for (time_passed = 0; time_passed < simulation_time; time_passed++) {
    if (time_passed % 600 == 0) {
      is_daytime = !is_daytime;
    }
    if (car_arrival_timer == 0) {
      car_arrival_timer = rand() % car_arrival_rate + 1;
      int direction = rand() % 3;
      car_count[direction]++;
      direction_counts[direction]++;
      total_cars++;
    }
    car_arrival_timer--;
    if (car_departure_timer == 0) {
      car_departure_timer = rand() % car_departure_rate + 1;
      int direction = rand() % 3;
      car_count[direction]--;
      total_cars_departed++;
    }
    car_departure_timer--;
    
    if (is_daytime) {
      if (time_passed % 30 == 0) {
        traffic_light_states[0] = 1;
        traffic_light_states[1] = 0;
        traffic_light_states[2] = 0;
      } else if (time_passed % 60 == 0) {
        traffic_light_states[0] = 0;
        traffic_light_states[1] = 1;
        traffic_light_states[2] = 0;
      } else if (time_passed % 90 == 0) {
        traffic_light_states[0] = 0;
        traffic_light_states[1] = 0;
        traffic_light_states[2] = 1;
      }
    } else {
      if (car_count[0] > car_count[1] && car_count[0] > car_count[2]) {
        traffic_light_states[0] = 1;
        traffic_light_states[1] = 0;
        traffic_light_states[2] = 0;
      } else if (car_count[1] > car_count[0] && car_count[1] > car_count[2]) {
        traffic_light_states[0] = 0;
        traffic_light_states[1] = 1;
        traffic_light_states[2] = 0;
      } else if (car_count[2] > car_count[0] && car_count[2] > car_count[1]) {
        traffic_light_states[0] = 0;
        traffic_light_states[1] = 0;
        traffic_light_states[2] = 1;
      } else {
        traffic_light_states[0] = 1;
        traffic_light_states[1] = 1;
        traffic_light_states[2] = 1;
      }
    }
    
    printf("%6d | ", time_passed);
    for (int i = 0; i < 3; i++) {
      if (traffic_light_states[i] == 1) {
        printf("Green  | ");
      } else {
        printf("Red    | ");
      }
    }
    for (int i = 0; i < 3; i++) {
      printf("%6d  | ", car_count[i]);
    }
    for (int i = 0; i < 3; i++) {
      printf("%6d  | ", direction_counts[i]);
    }
    printf("\n");
  }

  printf("\n");
  printf("Total cars: %d\n", total_cars);
  printf("Total cars departed: %d\n", total_cars_departed);
  printf("Average time spent waiting: %d\n", average_time_spent_waiting);
  printf("Max time spent waiting: %d\n", max_time_spent_waiting);
  printf("Min time spent waiting: %d\n", min_time_spent_waiting);

  return 0;
}