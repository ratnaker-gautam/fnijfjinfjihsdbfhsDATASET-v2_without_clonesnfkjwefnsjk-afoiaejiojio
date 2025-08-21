//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct{
  int red;
  int yellow;
  int green;
} TrafficLight;

void setTrafficLight(TrafficLight *light, int color){
  switch(color){
    case 1:
      light->red = 0;
      light->yellow = 0;
      light->green = 1;
      break;
    case 2:
      light->red = 1;
      light->yellow = 0;
      light->green = 0;
      break;
    case 3:
      light->red = 0;
      light->yellow = 1;
      light->green = 0;
      break;
    case 4:
      light->red = 0;
      light->yellow = 0;
      light->green = 0;
      break;
  }
}

void displayTrafficLight(TrafficLight *light){
  printf("Red = %d, Yellow = %d, Green = %d\n", light->red, light->yellow, light->green);
}

int main(){
  srand(time(0));
  TrafficLight light = {0, 0, 1};
  int color;
  
  while(1){
    color = rand() % 4 + 1;
    setTrafficLight(&light, color);
    displayTrafficLight(&light);
    sleep(1);
  }
  
  return 0;
}