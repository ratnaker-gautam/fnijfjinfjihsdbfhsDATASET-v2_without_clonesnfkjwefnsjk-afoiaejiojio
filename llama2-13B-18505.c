//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_PACKET_LEN 512

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = inet_addr("127.0.0.1")
  };

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  char buffer[MAX_PACKET_LEN];
  printf("Client: Please enter a message (max %d bytes)\n", MAX_CLIENT_LEN);
  fgets(buffer, MAX_CLIENT_LEN, stdin);

  // Invasive sending
  send(sock, buffer, strlen(buffer), 0);

  char *message = "Server: Hello, client!";
  send(sock, message, strlen(message), 0);

  char *client_message = "Client: How are you?";
  send(sock, client_message, strlen(client_message), 0);

  char *server_message = "Server: I'm fine, thank you!";
  send(sock, server_message, strlen(server_message), 0);

  // Invasive receiving
  recv(sock, buffer, MAX_PACKET_LEN, 0);
  printf("Server: %s\n", buffer);

  recv(sock, buffer, MAX_PACKET_LEN, 0);
  printf("Client: %s\n", buffer);

  recv(sock, buffer, MAX_PACKET_LEN, 0);
  printf("Server: %s\n", buffer);

  close(sock);
  return 0;
}