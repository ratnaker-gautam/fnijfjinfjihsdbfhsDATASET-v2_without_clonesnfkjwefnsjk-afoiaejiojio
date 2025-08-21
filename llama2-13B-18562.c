//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];

  // Create the server socket
  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for clients...\n");

  while (1) {
    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Client connected! IP: %s, Port: %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Handle client messages
    while (1) {
      recvfrom(client_sock, buffer, 255, 0, NULL, NULL);
      printf("Received message from client: %s\n", buffer);

      // Send a response back to the client
      char *message = "Thank you for your message!";
      sendto(client_sock, message, strlen(message), 0,
             (struct sockaddr *)&client, sizeof(client));

      // Check if the client has disconnected
      if (recvfrom(client_sock, buffer, 255, 0, NULL, NULL) < 0) {
        perror("recvfrom failed");
        break;
      }
    }

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}