//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
// Performance-Critical Component example program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void performance_critical_function(int);
void non_performance_critical_function(int);

// Global variables
int global_variable;

int main(void) {
  // Initialize global variable
  global_variable = 0;

  // Call performance-critical function
  performance_critical_function(10);

  // Call non-performance-critical function
  non_performance_critical_function(10);

  // Return 0
  return 0;
}

// Performance-critical function
void performance_critical_function(int n) {
  // Initialize local variable
  int local_variable = 0;

  // Performance-critical code
  for (int i = 0; i < n; i++) {
    local_variable++;
  }

  // Update global variable
  global_variable = local_variable;
}

// Non-performance-critical function
void non_performance_critical_function(int n) {
  // Initialize local variable
  int local_variable = 0;

  // Non-performance-critical code
  for (int i = 0; i < n; i++) {
    local_variable++;
  }

  // Print result
  printf("Non-performance-critical function result: %d\n", local_variable);
}