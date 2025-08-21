//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Romeo and Juliet love story
int main() {
  // Declare Romeo and Juliet's temperatures
  float romeoTemp, julietTemp;
  
  // Initialize the random number generator
  srand(time(NULL));
  
  // Set the initial temperatures
  romeoTemp = 37.0;
  julietTemp = 36.5;
  
  // Declare the time
  int time = 0;
  
  // The love story begins
  while (true) {
    // Print the time and the temperatures
    printf("Time: %d\n", time);
    printf("Romeo's temperature: %.1f\n", romeoTemp);
    printf("Juliet's temperature: %.1f\n", julietTemp);
    
    // Romeo's temperature fluctuates
    romeoTemp += (rand() % 3) / 10.0;
    
    // Juliet's temperature fluctuates
    julietTemp += (rand() % 3) / 10.0;
    
    // Check if Romeo and Juliet are too hot
    if (romeoTemp > 38.0 || julietTemp > 38.0) {
      printf("Romeo and Juliet are too hot! They need to cool down.\n");
      
      // Romeo and Juliet cool down
      romeoTemp -= (rand() % 3) / 10.0;
      julietTemp -= (rand() % 3) / 10.0;
    }
    
    // Check if Romeo and Juliet are too cold
    if (romeoTemp < 36.0 || julietTemp < 36.0) {
      printf("Romeo and Juliet are too cold! They need to warm up.\n");
      
      // Romeo and Juliet warm up
      romeoTemp += (rand() % 3) / 10.0;
      julietTemp += (rand() % 3) / 10.0;
    }
    
    // Check if Romeo and Juliet are the same temperature
    if (romeoTemp == julietTemp) {
      printf("Romeo and Juliet are the same temperature! They are in perfect harmony.\n");
    }
    
    // Increment the time
    time++;
  }
  
  return 0;
}