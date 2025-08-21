//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define MSG_SIZE 1024

int main() {
  // Create a TCP socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Failed to create socket");
    exit(EXIT_FAILURE);
  }

  // Connect to the server.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Failed to connect to server");
    exit(EXIT_FAILURE);
  }

  // Send a request to the server.
  char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("Failed to send request");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server.
  char response[MSG_SIZE];
  int bytes_received = recv(sockfd, response, MSG_SIZE, 0);
  if (bytes_received == -1) {
    perror("Failed to receive response");
    exit(EXIT_FAILURE);
  }

  // Calculate the download speed.
  struct timeval start_time, end_time;
  gettimeofday(&start_time, NULL);

  int total_bytes_received = bytes_received;
  while (total_bytes_received < MSG_SIZE) {
    bytes_received = recv(sockfd, response, MSG_SIZE, 0);
    if (bytes_received == -1) {
      perror("Failed to receive response");
      exit(EXIT_FAILURE);
    }
    total_bytes_received += bytes_received;
  }

  gettimeofday(&end_time, NULL);

  long microseconds = (end_time.tv_sec - start_time.tv_sec) * 1000000 + (end_time.tv_usec - start_time.tv_usec);
  float download_speed = (float)total_bytes_received * 8 / microseconds;

  // Print the download speed.
  printf("Download speed: %.2f Mbps\n", download_speed);

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}