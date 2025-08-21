//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket for communication with the server
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == -1) {
    perror("Socket creation failed");
    return 1;
  }

  // Create a sockaddr_in structure to hold the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8888); // Port number for the server
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost address

  // Connect to the server
  if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("Connection failed");
    return 1;
  }

  // Send a command to the server to turn on the lights
  char command[1024] = "ON\n";
  if (write(socket_fd, command, strlen(command))!= strlen(command)) {
    perror("Write to socket failed");
    return 1;
  }

  // Read the response from the server
  char response[1024];
  if (read(socket_fd, response, sizeof(response)) < sizeof(response)) {
    perror("Read from socket failed");
    return 1;
  }

  // Print the response
  printf("Server response: %s\n", response);

  // Close the socket
  close(socket_fd);

  return 0;
}