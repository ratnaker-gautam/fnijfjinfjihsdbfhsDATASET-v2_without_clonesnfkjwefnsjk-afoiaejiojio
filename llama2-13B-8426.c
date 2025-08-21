//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  socklen_t clnt_len = sizeof(struct sockaddr_in);
  char buffer[256];

  // Server
  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    if ((conn_sock = accept(sock, (struct sockaddr *)&client, &clnt_len)) < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s, port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Read data from client
    read(conn_sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Send response back to client
    char *message = "Hello, client!";
    send(conn_sock, message, strlen(message), 0);

    close(conn_sock);
  }

  close(sock);
  return 0;
}

int main2(int argc, char *argv[]) {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  socklen_t clnt_len = sizeof(struct sockaddr_in);
  char buffer[256];

  // Client
  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  memset(&client, 0, sizeof(client));
  client.sin_family = AF_INET;
  client.sin_addr.s_addr = INADDR_LOOPBACK;
  client.sin_port = htons(8080);

  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Connecting failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected to server...\n");

  while (1) {
    char message[] = "Hello, server!";
    send(sock, message, strlen(message), 0);

    // Read response from server
    read(sock, buffer, 256);
    printf("Server response: %s\n", buffer);
  }

  close(sock);
  return 0;
}