//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Function to handle client requests
void handle_client(int sockfd) {
  // Read the request from the client
  char request[1024];
  read(sockfd, request, sizeof(request));

  // Parse the request to get the requested file
  char *file = strtok(request, " ");
  if (file == NULL) {
    // If the request is invalid, send a 400 Bad Request response
    char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
    write(sockfd, response, strlen(response));
    return;
  }

  // Send the requested file to the client
  FILE *fp = fopen(file, "r");
  if (fp == NULL) {
    // If the file cannot be found, send a 404 Not Found response
    char *response = "HTTP/1.1 404 Not Found\r\n\r\n";
    write(sockfd, response, strlen(response));
    return;
  }

  // Read the file contents into a buffer
  char buffer[1024];
  int bytes_read;
  while ((bytes_read = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
    // Write the buffer to the client
    write(sockfd, buffer, bytes_read);
  }

  // Close the file
  fclose(fp);

  // Close the socket
  close(sockfd);
}

int main(int argc, char **argv) {
  // Create a socket for the server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Could not create socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to the port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Could not bind socket to port");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(sockfd, 10) < 0) {
    perror("Could not listen for incoming connections");
    return EXIT_FAILURE;
  }

  // Loop forever, accepting and handling client requests
  while (1) {
    // Accept a client connection
    int clientfd = accept(sockfd, NULL, NULL);
    if (clientfd < 0) {
      perror("Could not accept client connection");
      continue;
    }

    // Handle the client request in a separate thread
    handle_client(clientfd);
  }

  // Close the server socket
  close(sockfd);

  return EXIT_SUCCESS;
}