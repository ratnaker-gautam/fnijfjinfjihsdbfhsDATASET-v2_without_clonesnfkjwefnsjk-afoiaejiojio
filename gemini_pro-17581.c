//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 100

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(struct sockaddr_in);
  char buffer[1024];

  // Create a TCP socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return 1;
  }

  // Set the server address and port
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, addrlen) == -1) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    return 1;
  }

  printf("Server is now listening for connections on port %d\n", PORT);

  // Loop to accept incoming connections and handle them
  while (1) {
    // Accept an incoming connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Print the client's IP address and port
    printf("Client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    // Receive a message from the client
    int recv_len = recv(client_socket, buffer, sizeof(buffer), 0);
    if (recv_len == -1) {
      perror("recv");
      continue;
    }

    // Print the received message
    printf("Client message: %s\n", buffer);

    // Send a message back to the client
    char *response = "Hello from the server!\n";
    int send_len = send(client_socket, response, strlen(response), 0);
    if (send_len == -1) {
      perror("send");
      continue;
    }

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}