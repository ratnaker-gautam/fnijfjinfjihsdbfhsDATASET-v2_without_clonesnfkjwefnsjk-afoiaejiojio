//Gemma-7B DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

struct SensorData {
  int sensor_id;
  float temperature;
  char timestamp[20];
};

int main() {
  int sockfd, newsockfd;
  struct SensorData sensor_data;
  char buffer[1024];
  struct sockaddr_in server_addr, client_addr;
  int client_len;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  while (1) {
    client_len = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    sensor_data.sensor_id = rand() % 10;
    sensor_data.temperature = (float)rand() / RAND_MAX;
    snprintf(sensor_data.timestamp, 20, "%s",ctime(NULL));

    sprintf(buffer, "Sensor ID: %d, Temperature: %.2f, Timestamp: %s", sensor_data.sensor_id, sensor_data.temperature, sensor_data.timestamp);

    write(newsockfd, buffer, strlen(buffer) + 1);

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}