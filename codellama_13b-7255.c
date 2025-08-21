//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, n;
  struct sockaddr_in server, client;
  char buffer[MAX_BUF_SIZE];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Initialize server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) == -1) {
    perror("listen");
    exit(1);
  }

  printf("Server started\n");

  while (1) {
    // Accept incoming connection
    int client_len = sizeof(client);
    int new_sockfd = accept(sockfd, (struct sockaddr *)&client, (socklen_t *)&client_len);
    if (new_sockfd == -1) {
      perror("accept");
      exit(1);
    }

    // Read message from client
    bzero(buffer, MAX_BUF_SIZE);
    n = read(new_sockfd, buffer, MAX_BUF_SIZE - 1);
    if (n < 0) {
      perror("read");
      exit(1);
    }

    // Print message from client
    printf("Client said: %s\n", buffer);

    // Send message to client
    char response[] = "Hello, client!";
    n = write(new_sockfd, response, strlen(response));
    if (n < 0) {
      perror("write");
      exit(1);
    }

    // Close connection
    close(new_sockfd);
  }

  return 0;
}