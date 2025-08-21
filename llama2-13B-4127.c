//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(void)
{
  int sock, client_sock;
  struct sockaddr_in server, client;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  client_sock = accept(sock, (struct sockaddr *)&client, sizeof(client));
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client IP address %s and port %d...\n",
         inet_ntoa(client.sin_addr), ntohs(client.sin_port));

  // Send and receive data
  while (1) {
    printf("Server> ");
    fgets(buffer, 256, stdin);
    send(client_sock, buffer, strlen(buffer), 0);

    char *message = NULL;
    recv(client_sock, &message, 256, 0);
    printf("Client< %s\n", message);

    free(message);
  }

  // Close the sockets
  close(sock);
  close(client_sock);

  return 0;
}