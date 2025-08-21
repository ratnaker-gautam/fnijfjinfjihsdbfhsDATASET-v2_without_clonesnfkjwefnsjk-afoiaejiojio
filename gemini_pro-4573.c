//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Define the number of disks
#define NUM_DISKS 3

// Define the semaphore
sem_t semaphore;

// Define the threads
pthread_t threads[NUM_DISKS];

// Define the towers
int towers[3][NUM_DISKS];

// Define the current tower
int current_tower = 0;

// Define the next tower
int next_tower = 1;

// Define the function to move a disk
void move_disk(int disk) {
  // Get the current tower
  int current_tower = towers[0][disk];

  // Get the next tower
  int next_tower = towers[1][disk];

  // Move the disk from the current tower to the next tower
  towers[current_tower][disk] = 0;
  towers[next_tower][disk] = 1;

  // Update the current tower
  current_tower = next_tower;

  // Update the next tower
  next_tower = (next_tower + 1) % 3;
}

// Define the function to solve the Tower of Hanoi problem
void solve_tower_of_hanoi() {
  // Solve the Tower of Hanoi problem for each disk
  for (int i = 0; i < NUM_DISKS; i++) {
    // Create a thread to move the disk
    pthread_create(&threads[i], NULL, (void *)move_disk, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_DISKS; i++) {
    pthread_join(threads[i], NULL);
  }
}

// Define the main function
int main() {
  // Initialize the semaphore
  sem_init(&semaphore, 0, 1);

  // Initialize the towers
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < NUM_DISKS; j++) {
      towers[i][j] = 0;
    }
  }

  // Solve the Tower of Hanoi problem
  solve_tower_of_hanoi();

  // Destroy the semaphore
  sem_destroy(&semaphore);

  return 0;
}