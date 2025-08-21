//GEMINI-pro DATASET v1.0 Category: Networking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int server_fd, new_socket;
  struct sockaddr_in address;
  int addrlen = sizeof(address);

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the address
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Bind the socket to the address
  if (bind(server_fd, (struct sockaddr *)&address, addrlen) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept a connection
  new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
  if (new_socket < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  // Read the message from the client
  char buffer[1024];
  read(new_socket, buffer, 1024);

  // Convert the message to a number
  int number = atoi(buffer);

  // Calculate the hypotenuse using the Pythagorean theorem
  double hypotenuse = sqrt(pow(number, 2) + pow(number, 2));

  // Convert the hypotenuse to a string
  char hypotenuse_str[1024];
  sprintf(hypotenuse_str, "%f", hypotenuse);

  // Send the hypotenuse to the client
  send(new_socket, hypotenuse_str, strlen(hypotenuse_str), 0);

  // Close the socket
  close(new_socket);
  close(server_fd);

  return 0;
}