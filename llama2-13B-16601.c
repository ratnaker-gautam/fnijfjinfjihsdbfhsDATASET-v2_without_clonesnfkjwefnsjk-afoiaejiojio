//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_client(int sock) {
  char buffer[1024];
  int len = recv(sock, buffer, 1024, 0);
  if (len > 0) {
    printf("Client message: %s\n", buffer);
    if (strcmp(buffer, "Hello") == 0) {
      // Recursively call the function to handle the client message
      recv_client(sock);
    } else {
      // Send a response back to the client
      send(sock, "Hello, server!", 12, 0);
    }
  }
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Server listening on port %d...\n", PORT);

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  recv_client(client_sock);

  close(client_sock);
  close(sock);

  return 0;
}