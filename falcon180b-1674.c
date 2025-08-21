//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define GREEN_TIME 10
#define YELLOW_TIME 3
#define RED_TIME 20
#define TOTAL_TIME (GREEN_TIME + YELLOW_TIME + RED_TIME)

// Function prototypes
void initialize();
void green_light();
void yellow_light();
void red_light();
void change_light();

int main() {
  initialize();

  while(1) {
    green_light();
    change_light();
    yellow_light();
    change_light();
    red_light();
    change_light();
  }

  return 0;
}

// Function to initialize the traffic light
void initialize() {
  system("clear");
  printf("Traffic Light Controller\n");
}

// Function to display green light
void green_light() {
  printf("\n\n");
  printf("      ");
  for(int i=0; i<GREEN_TIME; i++) {
    printf("*");
    fflush(stdout);
    usleep(1000000*GREEN_TIME/TOTAL_TIME);
  }
}

// Function to display yellow light
void yellow_light() {
  printf("\n\n");
  printf("  ");
  for(int i=0; i<YELLOW_TIME; i++) {
    printf("*");
    fflush(stdout);
    usleep(1000000*YELLOW_TIME/TOTAL_TIME);
  }
}

// Function to display red light
void red_light() {
  printf("\n\n");
  printf("      ");
  for(int i=0; i<RED_TIME; i++) {
    printf("*");
    fflush(stdout);
    usleep(1000000*RED_TIME/TOTAL_TIME);
  }
}

// Function to change the light
void change_light() {
  printf("\n\n");
  printf("Changing to next light...\n");
  printf("Press Enter to continue.\n");
  fflush(stdout);
  getchar();
}