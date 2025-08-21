//Gemma-7B DATASET v1.0 Category: Smart home light control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define MAX_CLIENT_CONN 10

// Define the light control structure
typedef struct LightControl {
  int light_id;
  char color[10];
  int brightness;
} LightControl;

// Function to send light control commands to the server
void sendLightControlCommand(LightControl *light_control) {
  int sockfd;
  struct sockaddr_in server_addr;
  char message[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

  // Connect to the server
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_family = AF_INET;
  connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Prepare the message
  sprintf(message, "light_id=%d,color=%s,brightness=%d", light_control->light_id, light_control->color, light_control->brightness);

  // Send the message
  write(sockfd, message, strlen(message));

  // Close the socket
  close(sockfd);
}

int main() {
  // Create an array of light control structures
  LightControl lights[10] = {
    {1, "red", 50},
    {2, "green", 25},
    {3, "blue", 75}
  };

  // Send light control commands to the server
  for (int i = 0; i < 10; i++) {
    sendLightControlCommand(&lights[i]);
  }

  return 0;
}