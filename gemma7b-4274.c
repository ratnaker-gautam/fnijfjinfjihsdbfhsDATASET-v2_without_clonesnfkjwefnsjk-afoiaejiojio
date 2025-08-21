//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIM_TIME 1000

int main() {
  int nSimulations = 10;
  for (int sim = 0; sim < nSimulations; sim++) {
    int seed = time(NULL) + sim;
    srand(seed);

    int minTemp = -20;
    int maxTemp = 20;
    int currentTemp = minTemp + rand() % (maxTemp - minTemp + 1);

    int precipitation = rand() % 2;
    char weatherCondition = 'C';

    switch (precipitation) {
      case 0:
        weatherCondition = 'S';
        break;
      case 1:
        weatherCondition = 'R';
        break;
    }

    int time = 0;
    while (time < MAX_SIM_TIME) {
      int changeInTemp = rand() % 5;
      currentTemp += changeInTemp;

      if (currentTemp < minTemp) {
        currentTemp = minTemp;
      } else if (currentTemp > maxTemp) {
        currentTemp = maxTemp;
      }

      int precipitationProbability = rand() % 10;
      if (precipitationProbability == 0 && weatherCondition == 'R') {
        currentTemp -= 2;
      }

      time++;
    }

    printf("Simulation %d:\n", sim + 1);
    printf("Current temperature: %d\n", currentTemp);
    printf("Weather condition: %c\n", weatherCondition);
    printf("\n");
  }

  return 0;
}