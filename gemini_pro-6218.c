//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>

// Define the maximum size of the message that can be sent or received
#define MAX_MSG_SIZE 1024

// Define the port number that the server will listen on
#define SERVER_PORT 8080

// Declare the variables that will be used to store the socket descriptor and the client's address
int sockfd, client_sockfd;
struct sockaddr_in server_addr, client_addr;

// Declare the functions that will be used to handle the server and client connections
void handle_server_connection();
void handle_client_connection();

int main() {
  // Create a socket that will be used to listen for incoming connections
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address and port number
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(SERVER_PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  printf("Server is listening on port %d\n", SERVER_PORT);

  // Accept incoming connections and handle them in a separate thread
  while (1) {
    // Accept the incoming connection
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr);
    if (client_sockfd == -1) {
      perror("Error accepting connection");
      continue;
    }

    // Create a new thread to handle the client connection
    pthread_t thread;
    pthread_create(&thread, NULL, handle_client_connection, NULL);
  }

  // Close the server socket
  close(sockfd);

  return EXIT_SUCCESS;
}

void handle_server_connection() {
  // Receive the message from the client
  char msg[MAX_MSG_SIZE];
  memset(msg, 0, sizeof(msg));
  if (recv(client_sockfd, msg, sizeof(msg), 0) == -1) {
    perror("Error receiving message");
  }

  // Print the message to the console
  printf("Server received message: %s\n", msg);

  // Send a response to the client
  char response[] = "Hello from the server!";
  if (send(client_sockfd, response, strlen(response), 0) == -1) {
    perror("Error sending response");
  }

  // Close the client socket
  close(client_sockfd);
}

void handle_client_connection() {
  // Send a message to the server
  char msg[] = "Hello from the client!";
  if (send(client_sockfd, msg, strlen(msg), 0) == -1) {
    perror("Error sending message");
  }

  // Receive the response from the server
  char response[MAX_MSG_SIZE];
  memset(response, 0, sizeof(response));
  if (recv(client_sockfd, response, sizeof(response), 0) == -1) {
    perror("Error receiving response");
  }

  // Print the response to the console
  printf("Client received response: %s\n", response);

  // Close the client socket
  close(client_sockfd);
}