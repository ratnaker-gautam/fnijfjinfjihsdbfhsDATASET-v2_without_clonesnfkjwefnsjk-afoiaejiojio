//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: scientific

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_PACKET 1024

int main() {
  int sockfd, valread, valwrite;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[MAX_PACKET];
  char* message = "Hello, World!";

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    return 1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(12345);

  if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(sockfd, 5) < 0) {
    perror("listen failed");
    return 1;
  }

  for (;;) {
    valread = sizeof(cli_addr);
    valwrite = sizeof(cli_addr);

    if ((sockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &valread)) < 0) {
      perror("accept failed");
      return 1;
    }

    printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    if (read(sockfd, buffer, MAX_PACKET) < 0) {
      perror("read failed");
      return 1;
    }

    printf("Client message: %s\n", buffer);

    send(sockfd, message, strlen(message), 0);

    printf("Sent message: %s\n", message);

    close(sockfd);
  }

  return 0;
}