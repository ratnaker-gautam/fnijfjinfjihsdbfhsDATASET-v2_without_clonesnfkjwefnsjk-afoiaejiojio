//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

int main() {
  // Create a socket and bind it to a port
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in sockaddr;
  memset(&sockaddr, 0, sizeof(sockaddr));
  sockaddr.sin_family = AF_INET;
  sockaddr.sin_port = htons(8080);
  sockaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&sockaddr, sizeof(sockaddr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Start listening for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  struct sockaddr_in client_sockaddr;
  socklen_t client_sockaddr_len = sizeof(client_sockaddr);
  int client_sockfd = accept(sockfd, (struct sockaddr *)&client_sockaddr, &client_sockaddr_len);
  if (client_sockfd == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Send a welcome message to the client
  char *welcome_message = "Welcome to the TCP server!\n";
  if (send(client_sockfd, welcome_message, strlen(welcome_message), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive data from the client and echo it back
  char buffer[1024];
  while (1) {
    memset(buffer, 0, sizeof(buffer));
    if (recv(client_sockfd, buffer, sizeof(buffer), 0) == -1) {
      perror("recv");
      exit(EXIT_FAILURE);
    }

    if (strcmp(buffer, "exit\n") == 0) {
      break;
    }

    // Display the received data
    printf("Received from client: %s", buffer);

    // Echo the data back to the client
    if (send(client_sockfd, buffer, strlen(buffer), 0) == -1) {
      perror("send");
      exit(EXIT_FAILURE);
    }
  }

  // Close the client socket
  if (close(client_sockfd) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  // Close the server socket
  if (close(sockfd) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  return 0;
}