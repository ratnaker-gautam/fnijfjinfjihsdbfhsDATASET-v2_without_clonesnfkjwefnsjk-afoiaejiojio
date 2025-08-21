//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_CLIENT_LENGTH];

  // Server side
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for connections...\n");

  while (1) {
    client_len = sizeof(client_addr);
    if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
      perror("accept failed");
      exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));

    // Receive data from client
    recv(sock, buffer, MAX_CLIENT_LENGTH, 0);
    printf("Client message: %s\n", buffer);

    // Send data back to client
    char* message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close connection
    close(sock);
  }

  return 0;
}