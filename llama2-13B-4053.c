//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int bytes_sent, bytes_received;
  float average_latency = 0;
  int num_samples = 0;

  // Initialize the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set address and port number for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    cli_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (cli_sock < 0) {
      perror("accept failed");
      exit(1);
    }

    printf("Connection accepted from client IP address: %s\n",
           inet_ntoa(client.sin_addr));

    // Read data from the client
    bytes_received = read(cli_sock, buffer, BUFFER_SIZE);
    if (bytes_received < 0) {
      perror("read failed");
      exit(1);
    }

    // Calculate the average latency for the connection
    average_latency = (float)(bytes_received / num_samples) * 1000;
    num_samples++;

    // Print the average latency
    printf("Average latency: %f ms\n", average_latency);

    // Send a response back to the client
    bytes_sent = send(cli_sock, "Hello, client!", 13, 0);
    if (bytes_sent < 0) {
      perror("send failed");
      exit(1);
    }

    // Close the client socket
    close(cli_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}