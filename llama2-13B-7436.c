//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int bytes_sent, bytes_recv;
  float avg_time, avg_size, avg_speed;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket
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
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("Accept failed");
      continue;
    }

    printf("Connection accepted from client IP address: %s, port %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Read data from the client
    bytes_recv = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_recv < 0) {
      perror("Recv failed");
      close(client_sock);
      continue;
    }

    // Calculate the average time, size, and speed
    avg_time = (float)bytes_recv / 1000;
    avg_size = (float)bytes_recv;
    avg_speed = (float)avg_size / avg_time;

    printf("Client sent %d bytes in %d milliseconds, average speed: %f bytes/ms\n",
           bytes_recv, avg_time, avg_speed);

    // Send a response back to the client
    bytes_sent = send(client_sock, "Hello, client!", 13, 0);
    if (bytes_sent < 0) {
      perror("Send failed");
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}