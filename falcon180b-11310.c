//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

#define PORT 110
#define BUFFER_SIZE 1024

void main() {
  int sockfd;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];
  char username[20] = "username";
  char password[20] = "password";
  char command[50] = "STAT";
  int n;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr("localhost");

  connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

  printf("Connected to server\n");

  send(sockfd, username, strlen(username), 0);
  send(sockfd, password, strlen(password), 0);

  printf("Sent username and password\n");

  recv(sockfd, buffer, BUFFER_SIZE, 0);

  printf("Received server response: %s\n", buffer);

  if (strstr(buffer, "+OK")) {
    send(sockfd, command, strlen(command), 0);

    printf("Sent command: %s\n", command);

    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Received server response: %s\n", buffer);
  }

  close(sockfd);
}