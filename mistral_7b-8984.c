//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: enthusiastic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 1024
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[]) {
  int sockfd, new_sockfd, read_size;
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE], client_message[MAX_LINE], server_message[MAX_LINE];

  // Initialize socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the address structure
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  listen(sockfd, 3);

  printf("Listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (new_sockfd < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read the message from the client
    read_size = recv(new_sockfd, client_message, MAX_LINE, 0);
    if (read_size < 0) {
      perror("recv failed");
      exit(EXIT_FAILURE);
    }

    // Print the message received from the client
    printf("Received message: %s\n", client_message);

    // Create a unique response
    strcpy(server_message, "You said: ");
    strcat(server_message, client_message);
    strcat(server_message, "! I hear you loud and clear.");

    // Send the message back to the client
    send(new_sockfd, server_message, strlen(server_message), 0);

    // Close the connection
    close(new_sockfd);
  }

  return 0;
}