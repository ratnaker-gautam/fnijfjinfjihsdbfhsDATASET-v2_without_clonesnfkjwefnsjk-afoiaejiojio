//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int i, j, k, num_clients = 0;
  int sorted_array[10] = {3, 2, 1, 4, 5, 6, 7, 8, 9};

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn_sock < 0) {
      perror("accept failed");
      continue;
    }

    // Send the array to the client
    for (i = 0; i < 10; i++) {
      send(conn_sock, &sorted_array[i], sizeof(int), 0);
    }

    // Receive the client's sorted array
    recv(conn_sock, buffer, 256, 0);
    for (j = 0; j < 10; j++) {
      int temp = atoi(buffer + j * sizeof(int));
      sorted_array[j] = temp;
    }

    // Check if the client's array is sorted
    for (k = 0; k < 10; k++) {
      for (int x = k + 1; x < 10; x++) {
        if (sorted_array[k] > sorted_array[x]) {
          int temp = sorted_array[k];
          sorted_array[k] = sorted_array[x];
          sorted_array[x] = temp;
        }
      }
    }

    // Send the sorted array back to the client
    for (i = 0; i < 10; i++) {
      send(conn_sock, &sorted_array[i], sizeof(int), 0);
    }

    num_clients++;

    // Close the connection
    close(conn_sock);
  }

  return 0;
}