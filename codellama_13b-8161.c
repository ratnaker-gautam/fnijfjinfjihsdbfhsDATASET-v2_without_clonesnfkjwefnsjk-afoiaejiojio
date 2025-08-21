//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: Sherlock Holmes
/*
 * Website Uptime Monitor
 *
 * By Sherlock Holmes
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 80
#define TIMEOUT 10

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <website>\n", argv[0]);
    return 1;
  }

  struct sockaddr_in address;
  int sock;

  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    return 1;
  }

  address.sin_family = AF_INET;
  address.sin_port = htons(PORT);

  if (inet_pton(AF_INET, argv[1], &address.sin_addr) <= 0) {
    printf("Invalid IP address: %s\n", argv[1]);
    return 1;
  }

  if (connect(sock, (struct sockaddr *)&address, sizeof(address)) == -1) {
    perror("connect");
    return 1;
  }

  time_t start = time(NULL);
  time_t end = time(NULL);

  while (difftime(end, start) < TIMEOUT) {
    char buffer[256];
    ssize_t bytes_read = recv(sock, buffer, sizeof(buffer), 0);

    if (bytes_read == -1) {
      perror("recv");
      return 1;
    } else if (bytes_read == 0) {
      printf("Connection closed\n");
      return 0;
    }

    printf("Received %zd bytes: %.*s\n", bytes_read, (int)bytes_read, buffer);
  }

  printf("Timeout reached\n");

  close(sock);

  return 0;
}