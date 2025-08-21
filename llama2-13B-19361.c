//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

// Declare the socket and other stuff
int sock;
struct sockaddr_in server, client;
int client_len = 0;
int server_len = 0;

void handle_connection(int sock) {
  // Listen for incoming connections
  printf("Listening for incoming connections...\n");

  // Accept an incoming connection
  printf("Accepting incoming connection...\n");
  sock = accept(sock, (struct sockaddr *)&client, &client_len);

  // Handle the connection
  printf("Connection accepted! Now let's get this party started...\n");

  // Send a message to the client
  printf("Server: Hey there, client! How's it going?\n");
  send(sock, "Server: Hey there, client! How's it going?\n", 30, 0);

  // Receive a message from the client
  printf("Client: Hey server! I'm doing great, thanks for asking!\n");
  recv(sock, "Client: Hey server! I'm doing great, thanks for asking!", 30, 0);

  // Close the connection
  printf("Closing connection...\n");
  close(sock);
}

int main() {
  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Bind the socket to the address and port
  bind(sock, (struct sockaddr *)&server, sizeof(server));

  // Listen for incoming connections
  listen(sock, 3);

  // Handle incoming connections
  while (1) {
    printf("Waiting for incoming connections...\n");
    sock = accept(sock, (struct sockaddr *)&client, &client_len);
    handle_connection(sock);
  }

  // Close the socket
  close(sock);

  return 0;
}