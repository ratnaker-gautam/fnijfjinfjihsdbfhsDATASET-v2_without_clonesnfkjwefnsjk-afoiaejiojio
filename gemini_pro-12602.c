//GEMINI-pro DATASET v1.0 Category: Networking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 256

// Function to print the welcome message
void welcome(int sockfd) {
  char welcome_msg[] = "Welcome to the Brave Networking Server!\n";
  send(sockfd, welcome_msg, strlen(welcome_msg), 0);
}

// Function to handle the echo request
void echo(int sockfd) {
  char recv_buf[MAX_LINE], send_buf[MAX_LINE];
  int n;

  // Receive the message from the client
  n = recv(sockfd, recv_buf, MAX_LINE, 0);
  if (n <= 0) {
    perror("Error receiving message");
    return;
  }

  // Echo the message back to the client
  send(sockfd, recv_buf, n, 0);
}

// Main function
int main() {
  int sockfd, new_sockfd, cli_len;
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept incoming connections
  while (1) {
    cli_len = sizeof(cli_addr);
    new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);
    if (new_sockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Print the welcome message
    welcome(new_sockfd);

    // Echo the messages from the client
    while (1) {
      echo(new_sockfd);
    }

    // Close the connection
    close(new_sockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}