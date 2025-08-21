//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  int result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (result < 0) {
    perror("connect() failed");
    close(sock);
    return 3;
  }

  char buffer[1024];
  int bytes_read = recv(sock, buffer, 1024, 0);
  if (bytes_read < 0) {
    perror("recv() failed");
    close(sock);
    return 4;
  }

  int port = ntohs(buffer[0]);
  printf("Port %d is open\n", port);

  for (int i = 1; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, argv[1], &client_addr.sin_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket() failed");
      continue;
    }

    result = connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
    if (result < 0) {
      perror("connect() failed");
      close(sock);
      continue;
    }

    char send_buffer[1024];
    sprintf(send_buffer, "Hello, client %d!", i);
    result = send(sock, send_buffer, strlen(send_buffer), 0);
    if (result < 0) {
      perror("send() failed");
      close(sock);
      continue;
    }

    char receive_buffer[1024];
    result = recv(sock, receive_buffer, 1024, 0);
    if (result < 0) {
      perror("recv() failed");
      close(sock);
      continue;
    }

    printf("Client %d said: %s\n", i, receive_buffer);

    close(sock);
  }

  close(sock);
  return 0;
}