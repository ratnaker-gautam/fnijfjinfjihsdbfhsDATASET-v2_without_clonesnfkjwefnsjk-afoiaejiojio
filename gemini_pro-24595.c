//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 80
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  // Check if the user provided an IP address
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    exit(1);
  }

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
    perror("setsockopt");
    exit(1);
  }

  // Create a sockaddr_in structure
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send a request to the server
  char *request = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a response from the server
  char buffer[BUFFER_SIZE];
  if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response to the console
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}