//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 256

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8888),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 5) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  char buffer[MAX_MESSAGE_LEN];
  printf("Client connected! Please enter a message: ");
  fgets(buffer, MAX_MESSAGE_LEN, stdin);

  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  getpeername(client_sock, (struct sockaddr*) &client_addr, &client_len);
  printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr));

  send(client_sock, buffer, strlen(buffer), 0);

  char message[MAX_MESSAGE_LEN];
  recv(client_sock, message, MAX_MESSAGE_LEN, 0);
  printf("Received message from client: %s\n", message);

  close(client_sock);

  return 0;
}