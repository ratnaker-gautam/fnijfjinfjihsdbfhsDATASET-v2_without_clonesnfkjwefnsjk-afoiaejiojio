//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAXLINE 512

void handle_socket(int sockfd) {
  char buffer[MAXLINE];
  int n;

  while (1) {
    memset(buffer, 0, MAXLINE);

    n = recv(sockfd, buffer, MAXLINE, 0);
    if (n <= 0) {
      // Handle error or EOF
      break;
    }

    // Process the received data
    printf("%s", buffer);
  }

  close(sockfd);
}

int main() {
  int sockfd = 0;
  struct sockaddr_in serv_addr;

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);

  // Convert the IP address to binary form
  if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    perror("Invalid IP address");
    exit(EXIT_FAILURE);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Handle the socket
  handle_socket(sockfd);

  return 0;
}