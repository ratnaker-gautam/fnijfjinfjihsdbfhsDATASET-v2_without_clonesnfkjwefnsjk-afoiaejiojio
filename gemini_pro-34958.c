//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // Bind the socket to an address.
  struct sockaddr_in sin;
  memset(&sin, 0, sizeof(sin));
  sin.sin_family = AF_INET;
  sin.sin_addr.s_addr = INADDR_ANY;
  sin.sin_port = htons(4444);
  if (bind(sockfd, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections.
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    return 1;
  }

  // Accept an incoming connection.
  struct sockaddr_in client_sin;
  socklen_t client_sin_len = sizeof(client_sin);
  int client_sockfd = accept(sockfd, (struct sockaddr *)&client_sin, &client_sin_len);
  if (client_sockfd < 0) {
    perror("accept");
    return 1;
  }

  // Read the message from the client.
  char message[1024];
  int message_len = recv(client_sockfd, message, sizeof(message), 0);
  if (message_len < 0) {
    perror("recv");
    return 1;
  }

  // Print the message to the console.
  printf("Message from client: %s\n", message);

  // Send a message back to the client.
  char response[1024];
  sprintf(response, "Hello, client!");
  int response_len = send(client_sockfd, response, strlen(response), 0);
  if (response_len < 0) {
    perror("send");
    return 1;
  }

  // Close the client socket.
  close(client_sockfd);

  // Close the server socket.
  close(sockfd);

  return 0;
}