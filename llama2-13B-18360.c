//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the number of processes and their CPU usage
int num_processes = 5;
float cpu_usage[5] = {0.2, 0.3, 0.5, 0.8, 1.0};

// Define the maximum memory limit for each process
int mem_limit[5] = {1000, 2000, 3000, 4000, 5000};

// Define the priority of each process
int prio[5] = {10, 20, 30, 40, 50};

// Define the current state of each process
int state[5] = {0, 0, 0, 0, 0};

// Function to calculate the maximum memory usage for each process
int max_mem_usage(int pid) {
  int i;
  int mem_used = 0;
  for (i = 0; i < num_processes; i++) {
    if (i != pid) {
      mem_used += mem_limit[i];
    }
  }
  return mem_used;
}

// Function to calculate the priority of each process
int cal_prio(int pid) {
  int i;
  int sum = 0;
  for (i = 0; i < num_processes; i++) {
    if (i != pid) {
      sum += cpu_usage[i];
    }
  }
  return prio[pid] + (sum / 10);
}

// Main function
int main() {
  int i;
  for (i = 0; i < num_processes; i++) {
    // Calculate the maximum memory usage for each process
    int mem_usage = max_mem_usage(i);
    // Calculate the priority of each process
    int prio = cal_prio(i);
    // Print the current state of each process
    printf("%d %f %d\n", i, cpu_usage[i], state[i]);
    // Update the current state of each process
    state[i] = prio;
    // Check if the process is overloaded
    if (mem_usage > mem_limit[i]) {
      state[i] = 2; // Overloaded
    }
  }
  return 0;
}