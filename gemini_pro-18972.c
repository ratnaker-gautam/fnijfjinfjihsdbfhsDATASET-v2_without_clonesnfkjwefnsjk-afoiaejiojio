//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Wow! A smart home automation system in C!

  // Step 1: Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Step 2: Bind the socket to an address and port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(12345);
  if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Step 3: Listen for connections
  if (listen(sock, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Step 4: Accept connections
  int newsock;
  while ((newsock = accept(sock, NULL, NULL)) >= 0) {
    // Step 5: Read data from the client
    char buffer[256];
    int n = read(newsock, buffer, sizeof(buffer));
    if (n < 0) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    // Step 6: Process the data
    if (strcmp(buffer, "lights on") == 0) {
      // Turn on the lights
      printf("Lights on!\n");
    } else if (strcmp(buffer, "lights off") == 0) {
      // Turn off the lights
      printf("Lights off!\n");
    } else if (strcmp(buffer, "thermostat up") == 0) {
      // Increase the thermostat temperature
      printf("Thermostat up!\n");
    } else if (strcmp(buffer, "thermostat down") == 0) {
      // Decrease the thermostat temperature
      printf("Thermostat down!\n");
    } else {
      // Send an error message
      printf("Invalid command!\n");
    }

    // Step 7: Write data to the client
    char response[] = "OK";
    n = write(newsock, response, sizeof(response));
    if (n < 0) {
      perror("write");
      exit(EXIT_FAILURE);
    }

    // Step 8: Close the connection
    close(newsock);
  }

  // Step 9: Close the socket
  close(sock);

  return 0;
}