//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 5

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port for HTTP
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  int connection_count = 0;
  while (connection_count < MAX_CONNECTIONS) {
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("Socket creation failed");
      break;
    }

    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, argv[1], &client_addr.sin_addr);

    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("Connection failed");
      close(client_sock);
      continue;
    }

    printf("Connection established with %s\n", inet_ntoa(client_addr.sin_addr));

    // Send a GET request to the server
    char request[] = "GET / HTTP/1.1\r\nHost: %s\r\n\r\n";
    send(client_sock, request, strlen(request), 0);

    // Receive the response from the server
    char response[4096];
    recv(client_sock, response, sizeof(response), 0);

    // Print the response
    printf("%s\n", response);

    // Close the connection
    close(client_sock);

    connection_count++;
  }

  close(sock);
  return 0;
}