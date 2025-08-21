//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      exit(1);
    }

    printf("New client connected. Entering recursive function...\n");

    recursive_chat_server(client_sock);

    close(client_sock);
  }

  return 0;
}

void recursive_chat_server(int client_sock) {
  char buffer[1024];
  int bytes_read;

  while (1) {
    printf("Server: ");
    fgets(buffer, 1024, stdin);
    bytes_read = strlen(buffer);

    // Send the message to the client
    send(client_sock, buffer, bytes_read, 0);

    // Receive the message from the client
    bytes_read = recv(client_sock, buffer, 1024, 0);

    if (bytes_read <= 0) {
      break;
    }

    printf("Client: %s\n", buffer);

    // Recursively call the function again
    recursive_chat_server(client_sock);
  }

  close(client_sock);
}