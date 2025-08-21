//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143

int main(int argc, char** argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server_address> <username>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char* server_address = argv[1];
  char* username = argv[2];

  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  inet_pton(AF_INET, server_address, &server_addr.sin_addr);
  server_addr.sin_port = htons(PORT);

  // Connect to the server.
  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Receive the welcome message.
  char buffer[1024];
  int n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("Received: %s\n", buffer);

  // Send the username.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "LOGIN %s\r\n", username);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the password prompt.
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("Received: %s\n", buffer);

  // Send the password.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "%s\r\n", "password");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the OK message.
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("Received: %s\n", buffer);

  // Send the LIST command.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "LIST \"\" *\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the list of mailboxes.
  while (1) {
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
      perror("recv");
      return EXIT_FAILURE;
    }
    printf("Received: %s\n", buffer);

    if (strcmp(buffer, ".\r\n") == 0) {
      break;
    }
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}