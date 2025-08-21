//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = inet_addr("www.google.com");
  if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send a request to the server
  char request[] = "GET / HTTP/1.1\r\nHost: www.google.com\r\nConnection: close\r\n\r\n";
  if (send(sock, request, strlen(request), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  char buffer[BUFFER_SIZE];
  int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Calculate the speed
  struct timeval start, end;
  gettimeofday(&start, NULL);
  while (bytes_received < 100000) {
    bytes_received += recv(sock, buffer, BUFFER_SIZE, 0);
  }
  gettimeofday(&end, NULL);
  double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
  double speed = bytes_received / elapsed_time;

  // Print the speed
  printf("Speed: %.2f KB/s\n", speed / 1024);

  // Close the socket
  close(sock);

  return EXIT_SUCCESS;
}