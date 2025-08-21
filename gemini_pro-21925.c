//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  struct sockaddr_in addr1, addr2;
  int sockfd1, sockfd2, status, opt = 1;

  printf("Creating sockets with harmony...\n");
  sockfd1 = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd1 < 0) {
    perror("Creating socket 1 failed");
    return EXIT_FAILURE;
  }

  sockfd2 = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd2 < 0) {
    perror("Creating socket 2 failed");
    return EXIT_FAILURE;
  }

  printf("Setting up addresses with grace...\n");
  memset(&addr1, 0, sizeof(addr1));
  memset(&addr2, 0, sizeof(addr2));
  addr1.sin_family = AF_INET;
  addr1.sin_port = htons(80);
  addr1.sin_addr.s_addr = inet_addr("127.0.0.1");
  addr2.sin_family = AF_INET;
  addr2.sin_port = htons(8080);
  addr2.sin_addr.s_addr = inet_addr("127.0.0.2");

  printf("Setting socket options with harmony...\n");
  status = setsockopt(sockfd1, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  if (status != 0) {
    perror("Setting socket option for socket 1 failed");
    return EXIT_FAILURE;
  }

  status = setsockopt(sockfd2, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  if (status != 0) {
    perror("Setting socket option for socket 2 failed");
    return EXIT_FAILURE;
  }

  printf("Binding sockets to addresses with serenity...\n");
  status = bind(sockfd1, (struct sockaddr *)&addr1, sizeof(addr1));
  if (status < 0) {
    perror("Binding socket 1 failed");
    return EXIT_FAILURE;
  }

  status = bind(sockfd2, (struct sockaddr *)&addr2, sizeof(addr2));
  if (status < 0) {
    perror("Binding socket 2 failed");
    return EXIT_FAILURE;
  }

  printf("Listening on sockets with patience...\n");
  status = listen(sockfd1, 1);
  if (status < 0) {
    perror("Listening on socket 1 failed");
    return EXIT_FAILURE;
  }

  status = listen(sockfd2, 1);
  if (status < 0) {
    perror("Listening on socket 2 failed");
    return EXIT_FAILURE;
  }

  printf("Waiting for connections with tranquility...\n");
  int new_sockfd1, new_sockfd2, client_addr_len;
  struct sockaddr_in client_addr1, client_addr2;
  client_addr_len = sizeof(client_addr1);
  new_sockfd1 = accept(sockfd1, (struct sockaddr *)&client_addr1, &client_addr_len);
  if (new_sockfd1 < 0) {
    perror("Accepting connection on socket 1 failed");
    return EXIT_FAILURE;
  }

  client_addr_len = sizeof(client_addr2);
  new_sockfd2 = accept(sockfd2, (struct sockaddr *)&client_addr2, &client_addr_len);
  if (new_sockfd2 < 0) {
    perror("Accepting connection on socket 2 failed");
    return EXIT_FAILURE;
  }

  printf("Connections established with harmony...\n");

  int read_status;
  char buffer[1024];

  while (1) {
    printf("Receiving data from socket 1 with patience...\n");
    memset(buffer, 0, sizeof(buffer));
    read_status = read(new_sockfd1, buffer, 1024);
    if (read_status < 0) {
      perror("Reading from socket 1 failed");
      return EXIT_FAILURE;
    } else if (read_status == 0) {
      printf("Client on socket 1 closed connection, merging branches...\n");
      break;
    }

    printf("Sending data to socket 2 with tranquility...\n");
    write(new_sockfd2, buffer, strlen(buffer));

    printf("Receiving data from socket 2 with patience...\n");
    memset(buffer, 0, sizeof(buffer));
    read_status = read(new_sockfd2, buffer, 1024);
    if (read_status < 0) {
      perror("Reading from socket 2 failed");
      return EXIT_FAILURE;
    } else if (read_status == 0) {
      printf("Client on socket 2 closed connection, merging branches...\n");
      break;
    }

    printf("Sending data to socket 1 with tranquility...\n");
    write(new_sockfd1, buffer, strlen(buffer));
  }

  printf("Closing connections with grace...\n");
  close(new_sockfd1);
  close(new_sockfd2);
  close(sockfd1);
  close(sockfd2);

  return EXIT_SUCCESS;
}