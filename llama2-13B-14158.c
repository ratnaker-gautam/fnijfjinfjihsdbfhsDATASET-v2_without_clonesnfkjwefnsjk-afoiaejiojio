//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    return 1;
  }

  int listen_fd = listen(sock, 3);
  if (listen_fd < 0) {
    perror("Listening failed");
    return 1;
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    int client_sock = accept(listen_fd, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &server_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("Connection from %s\n", client_ip);

    char buff[1024];
    read(client_sock, buff, 1024);
    printf("Received message: %s\n", buff);

    // This is where the magic happens!
    if (strstr(buff, "HELLO") != NULL) {
      send(client_sock, "Hello, world!", 12, 0);
    } else if (strstr(buff, "WHO") != NULL) {
      send(client_sock, "You are talking to a curious port scanner!", 25, 0);
    } else {
      send(client_sock, "I don't understand you!", 19, 0);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}