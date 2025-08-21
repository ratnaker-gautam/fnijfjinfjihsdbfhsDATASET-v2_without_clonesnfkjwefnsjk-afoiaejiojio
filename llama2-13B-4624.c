//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  int status = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (status < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  status = listen(sock, MAX_CONNECTIONS);
  if (status < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

  printf("Client IP: %s, Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  int port_range = PORT_RANGE;
  for (int i = 0; i < port_range; i++) {
    struct sockaddr_in target_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i + 1),
      .sin_addr = client_addr.sin_addr
    };

    int status = connect(client_sock, (struct sockaddr *)&target_addr, sizeof(target_addr));
    if (status < 0) {
      perror("connect failed");
      continue;
    }

    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Received message from client: %s\n", buffer);

    send(client_sock, "Hello, client!", 13, 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}