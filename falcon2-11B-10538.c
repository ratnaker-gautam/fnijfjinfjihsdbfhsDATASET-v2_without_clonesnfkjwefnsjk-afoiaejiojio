//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 10000

int main() {
  // Connect to the server
  struct sockaddr_in server_addr;
  int sockfd, portno;
  char *server_name = "www.example.com";
  portno = 80; // default port for HTTP

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(portno);
  server_addr.sin_addr.s_addr = inet_addr(server_name);

  // Initialize the socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket failed");
    exit(1);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  char buffer[MAX_PACKET_SIZE];
  int received = 0;

  printf("HTTP/1.1 200 OK\r\n");
  printf("Content-Type: text/html\r\n");
  printf("Connection: close\r\n");
  printf("\r\n");

  while (received < MAX_PACKET_SIZE) {
    // Read from the socket
    if (recv(sockfd, buffer + received, MAX_PACKET_SIZE - received, 0) < 0) {
      perror("recv failed");
      exit(1);
    }

    // Send back the same data to the client
    if (send(sockfd, buffer, MAX_PACKET_SIZE - received, 0) < 0) {
      perror("send failed");
      exit(1);
    }

    received += MAX_PACKET_SIZE - received;
  }

  return 0;
}