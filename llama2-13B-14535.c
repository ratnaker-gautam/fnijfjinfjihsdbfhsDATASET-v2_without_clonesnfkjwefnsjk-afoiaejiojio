//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  char *word;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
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

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Spell check the word
    printf("Client connected from %s...\n", inet_ntoa(client.sin_addr));
    printf("Please enter a word to spell check: ");
    fgets(buffer, 255, stdin);
    word = buffer;
    printf("Spell checking...\n");

    // Distribute the word to other servers
    for (int i = 0; i < 5; i++) {
      // Create a new socket
      int new_sock = socket(AF_INET, SOCK_STREAM, 0);
      if (new_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
      }

      // Set up the address of the other server
      struct sockaddr_in other_server;
      other_server.sin_family = AF_INET;
      other_server.sin_addr.s_addr = htonl(INADDR_ANY);
      other_server.sin_port = htons(PORT + i);

      // Connect to the other server
      if (connect(new_sock, (struct sockaddr *)&other_server, sizeof(other_server)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
      }

      // Send the word to the other server
      send(new_sock, word, strlen(word), 0);

      // Receive the response from the other server
      char response[256];
      recv(new_sock, response, 255, 0);

      // Print the response
      printf("Response from server %d: %s\n", i + 1, response);

      // Close the socket
      close(new_sock);
    }

    // Close the client socket
    close(client_sock);
  }

  return 0;
}