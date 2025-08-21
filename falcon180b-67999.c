//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main() {
  int sockfd = 0;
  struct sockaddr_in server_addr;
  char *hostname = "localhost";
  int host_len = strlen(hostname);
  char buffer[BUFFER_SIZE];
  int n;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Error creating socket\n");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  memcpy(&server_addr.sin_addr.s_addr, hostname, host_len);

  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    printf("Error connecting to server\n");
    exit(1);
  }

  printf("Connected to server\n");

  while (1) {
    memset(buffer, 0, BUFFER_SIZE);
    if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
      break;
    }
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
      printf("Error sending data\n");
      exit(1);
    }
  }

  close(sockfd);
  return 0;
}