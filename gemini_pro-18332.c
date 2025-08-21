//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLEN 1024

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[MAXLEN] = {0};
  time_t t;

  // Initialize the socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    return EXIT_FAILURE;
  }

  // Setting the socket options
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Binding the socket
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    return EXIT_FAILURE;
  }

  // Listening for connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    return EXIT_FAILURE;
  }

  // Accept the first connection
  if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
    perror("accept failed");
    return EXIT_FAILURE;
  }

  // Reading the request
  valread = read(new_socket, buffer, MAXLEN);
  printf("%s", buffer);

  // Preparing the response
  time(&t);
  char *response = "HTTP/1.1 200 OK\nDate: %s\nContent-Type: text/plain\nContent-Length: 12\n\nHello World!";
  sprintf(response, "HTTP/1.1 200 OK\nDate: %s\nContent-Type: text/plain\nContent-Length: 12\n\nHello World!", ctime(&t));

  // Sending the response
  write(new_socket, response, strlen(response));

  // Closing the connection
  close(new_socket);
  close(server_fd);

  return EXIT_SUCCESS;
}