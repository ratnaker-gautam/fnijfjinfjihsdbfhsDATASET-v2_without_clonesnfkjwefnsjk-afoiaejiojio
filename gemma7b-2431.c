//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

  // Define traffic light timings
  int green_time = 10;
  int yellow_time = 5;
  int red_time = 15;

  // Create a traffic light
  int traffic_light = 0;

  // Simulate traffic flow for 10 minutes
  int time = 0;
  while (time < 600)
  {

    // Display traffic light status
    switch (traffic_light)
    {
      case 0:
        printf("Traffic light is red.\n");
        break;
      case 1:
        printf("Traffic light is yellow.\n");
        break;
      case 2:
        printf("Traffic light is green.\n");
        break;
    }

    // Advance traffic light timer
    time++;
    if (time % green_time == 0)
    {
      traffic_light = 1;
    }
    else if (time % yellow_time == 0)
    {
      traffic_light = 2;
    }
    else if (time % red_time == 0)
    {
      traffic_light = 0;
    }
  }

  return 0;
}