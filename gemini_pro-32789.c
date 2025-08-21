//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define BUF_SIZE 1024
#define PORT 80
#define TIMEOUT_MS 1000

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  char *ip_address = argv[1];

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // Set the socket timeout
  struct timeval timeout;
  timeout.tv_sec = TIMEOUT_MS / 1000;
  timeout.tv_usec = (TIMEOUT_MS % 1000) * 1000;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
    perror("setsockopt");
    close(sockfd);
    return 1;
  }

  // Set the socket address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, ip_address, &addr.sin_addr) <= 0) {
    perror("inet_pton");
    close(sockfd);
    return 1;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    close(sockfd);
    return 1;
  }

  // Send a request to the server
  char request[] = "HEAD / HTTP/1.1\r\nHost: example.com\r\n\r\n";
  if (send(sockfd, request, sizeof(request), 0) < 0) {
    perror("send");
    close(sockfd);
    return 1;
  }

  // Receive a response from the server
  char buf[BUF_SIZE];
  int nbytes = recv(sockfd, buf, BUF_SIZE, 0);
  if (nbytes < 0) {
    perror("recv");
    close(sockfd);
    return 1;
  }

  // Close the socket
  close(sockfd);

  // Check if the server responded with a 200 OK status code
  if (nbytes >= 12 && strncmp(buf, "HTTP/1.1 200 OK", 12) == 0) {
    printf("Ping successful!\n");
    return 0;
  } else {
    printf("Ping failed.\n");
    return 1;
  }
}