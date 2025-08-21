//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: creative
int main() {
  int temperature, humidity, windSpeed;
  char weatherCondition[20];

  // Initialize variables
  temperature = 0;
  humidity = 0;
  windSpeed = 0;
  strcpy(weatherCondition, "Sunny");

  // Simulate weather changes
  while (1) {
    printf("\nCurrent weather: %s\n", weatherCondition);
    printf("Temperature: %d degrees Celsius\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind Speed: %d km/h\n\n", windSpeed);

    // Randomly change weather conditions
    switch (rand() % 5) {
      case 0:
        strcpy(weatherCondition, "Sunny");
        temperature = rand() % 41 + 10;
        humidity = rand() % 61 + 20;
        windSpeed = rand() % 21 + 5;
        break;
      case 1:
        strcpy(weatherCondition, "Cloudy");
        temperature = rand() % 31 + 10;
        humidity = rand() % 81 + 20;
        windSpeed = rand() % 11 + 5;
        break;
      case 2:
        strcpy(weatherCondition, "Rainy");
        temperature = rand() % 21 + 10;
        humidity = rand() % 91 + 20;
        windSpeed = rand() % 11 + 5;
        break;
      case 3:
        strcpy(weatherCondition, "Thunderstorm");
        temperature = rand() % 31 + 10;
        humidity = rand() % 81 + 20;
        windSpeed = rand() % 31 + 5;
        break;
      case 4:
        strcpy(weatherCondition, "Snowy");
        temperature = rand() % 1 + -10;
        humidity = rand() % 81 + 20;
        windSpeed = rand() % 11 + 5;
        break;
    }

    // Wait for 1 second before updating again
    sleep(1);
  }

  return 0;
}