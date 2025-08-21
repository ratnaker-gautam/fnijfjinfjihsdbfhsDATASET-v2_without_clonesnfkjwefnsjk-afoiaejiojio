//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int bytes_sent, bytes_recv;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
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

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    // Read data from the client
    bytes_recv = recv(client_sock, buffer, 256, 0);
    if (bytes_recv < 0) {
      perror("Recv failed");
      close(client_sock);
      continue;
    }

    // Print the received data
    printf("Received data: %s\n", buffer);

    // Calculate the statistical distribution of the received data
    char *words[10];
    int num_words = 0;
    for (int i = 0; i < bytes_recv; i++) {
      if (isspace(buffer[i])) {
        words[num_words++] = buffer + i;
      }
    }

    // Calculate the frequency of each word
    int freq[10];
    for (int i = 0; i < num_words; i++) {
      freq[i] = 1;
      for (int j = i + 1; j < num_words; j++) {
        if (strcmp(words[i], words[j]) == 0) {
          freq[i]++;
          break;
        }
      }
    }

    // Print the frequency distribution
    for (int i = 0; i < num_words; i++) {
      printf("%s: %d\n", words[i], freq[i]);
    }

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}