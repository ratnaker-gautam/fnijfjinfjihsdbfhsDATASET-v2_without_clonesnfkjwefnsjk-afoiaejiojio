//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
int main() {
  int max_floors = 10;
  int max_elevators = 5;
  int num_people = 20;
  int elevator_capacity = 5;
  int wait_time = 3;
  int travel_time = 2;
  // Initialize the elevator system
  struct Elevator {
    int current_floor;
    int destination_floor;
    int num_people;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
  };
  struct Elevator elevators[max_elevators];
  for (int i = 0; i < max_elevators; i++) {
    elevators[i].current_floor = 0;
    elevators[i].destination_floor = -1;
    elevators[i].num_people = 0;
    pthread_mutex_init(&elevators[i].mutex, NULL);
    pthread_cond_init(&elevators[i].cond, NULL);
  }
  // Initialize the people
  struct Person {
    int current_floor;
    int destination_floor;
  };
  struct Person people[num_people];
  for (int i = 0; i < num_people; i++) {
    people[i].current_floor = rand() % max_floors;
    people[i].destination_floor = rand() % max_floors;
  }
  // Main simulation loop
  while (1) {
    // Check if any people are waiting for an elevator
    for (int i = 0; i < num_people; i++) {
      if (people[i].current_floor != people[i].destination_floor) {
        // Find an elevator that is going to the person's destination floor
        int elevator_index = -1;
        for (int j = 0; j < max_elevators; j++) {
          if (elevators[j].destination_floor == people[i].destination_floor) {
            elevator_index = j;
            break;
          }
        }
        // If no elevator is going to the person's destination floor, find the closest elevator
        if (elevator_index == -1) {
          int min_distance = max_floors;
          for (int j = 0; j < max_elevators; j++) {
            int distance = abs(elevators[j].current_floor - people[i].current_floor);
            if (distance < min_distance) {
              min_distance = distance;
              elevator_index = j;
            }
          }
        }
        // Wait for the elevator to arrive
        pthread_mutex_lock(&elevators[elevator_index].mutex);
        while (elevators[elevator_index].destination_floor != people[i].destination_floor) {
          pthread_cond_wait(&elevators[elevator_index].cond, &elevators[elevator_index].mutex);
        }
        // Enter the elevator
        elevators[elevator_index].num_people++;
        pthread_mutex_unlock(&elevators[elevator_index].mutex);
        // Wait for the elevator to reach the person's destination floor
        while (elevators[elevator_index].current_floor != people[i].destination_floor) {
          sleep(travel_time);
        }
        // Exit the elevator
        pthread_mutex_lock(&elevators[elevator_index].mutex);
        elevators[elevator_index].num_people--;
        pthread_mutex_unlock(&elevators[elevator_index].mutex);
        // Update the person's current floor
        people[i].current_floor = people[i].destination_floor;
      }
    }
    // Check if any elevators are waiting for people
    for (int i = 0; i < max_elevators; i++) {
      if (elevators[i].num_people == 0 && elevators[i].destination_floor != -1) {
        // Wait for someone to enter the elevator
        pthread_mutex_lock(&elevators[i].mutex);
        while (elevators[i].num_people == 0) {
          pthread_cond_wait(&elevators[i].cond, &elevators[i].mutex);
        }
        // Travel to the next floor
        elevators[i].current_floor++;
        sleep(travel_time);
        // Check if anyone wants to get off the elevator
        for (int j = 0; j < num_people; j++) {
          if (people[j].current_floor == elevators[i].current_floor && people[j].destination_floor == elevators[i].destination_floor) {
            // Someone wants to get off the elevator
            elevators[i].num_people--;
          }
        }
        // Check if the elevator has reached its destination floor
        if (elevators[i].current_floor == elevators[i].destination_floor) {
          // The elevator has reached its destination floor
          elevators[i].destination_floor = -1;
          // Signal any waiting people that the elevator is ready
          pthread_cond_broadcast(&elevators[i].cond);
        }
        pthread_mutex_unlock(&elevators[i].mutex);
      }
    }
  }
  return 0;
}