//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: automated
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define MAX_MSG_SIZE 2048

int main() {
  // Initialize the socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the socket options.
  struct timeval tv;
  tv.tv_sec = 10;
  tv.tv_usec = 0;
  setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  // Specify the server address.
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  if (inet_aton("127.0.0.1", &serv_addr.sin_addr) == 0) {
    perror("inet_aton");
    return EXIT_FAILURE;
  }

  // Connect to the server.
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the HTTP request.
  char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  int n = write(sockfd, request, strlen(request));
  if (n < 0) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive the HTTP response.
  char response[MAX_MSG_SIZE];
  n = read(sockfd, response, MAX_MSG_SIZE);
  if (n < 0) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Check the HTTP status code.
  char *status_line = strtok(response, "\r\n");
  if (status_line == NULL) {
    fprintf(stderr, "Invalid HTTP response\n");
    return EXIT_FAILURE;
  }

  // Print the HTTP status code.
  char *status_code = strtok(status_line, " ");
  if (status_code == NULL) {
    fprintf(stderr, "Invalid HTTP response\n");
    return EXIT_FAILURE;
  }

  printf("HTTP status code: %s\n", status_code);

  // Close the socket.
  close(sockfd);

  // Return success if the status code is 200.
  if (strcmp(status_code, "200") == 0) {
    return EXIT_SUCCESS;
  } else {
    return EXIT_FAILURE;
  }
}