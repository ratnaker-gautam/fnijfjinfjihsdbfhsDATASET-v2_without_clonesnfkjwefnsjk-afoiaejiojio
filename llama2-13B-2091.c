//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char **argv) {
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
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);
  server_addr.sin_port = htons(PORT_RANGE);

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    return 3;
  }

  printf("Connected to %s\n", argv[1]);

  for (int i = 0; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(i);

    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket() failed");
      continue;
    }

    if (bind(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("bind() failed");
      close(client_sock);
      continue;
    }

    if (listen(client_sock, 1) < 0) {
      perror("listen() failed");
      close(client_sock);
      continue;
    }

    printf("Listening on port %d...\n", i);

    int client_len = sizeof(client_addr);
    if (getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
      perror("getpeername() failed");
      close(client_sock);
      continue;
    }

    printf("Connection from %s\n", inet_ntoa(client_addr.sin_addr));

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read() failed");
      close(client_sock);
      continue;
    }

    printf("Received message: %s\n", buffer);

    bytes_read = write(client_sock, "Hello, client!", 13);
    if (bytes_read < 0) {
      perror("write() failed");
      close(client_sock);
      continue;
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}