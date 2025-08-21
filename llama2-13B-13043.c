//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = htonl(INADDR_ANY);
  server.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    return 1;
  }

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    return 1;
  }

  char buffer[1024];
  while (1) {
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      break;
    }

    buffer[bytes_read] = '\0';

    if (strcmp(buffer, "HELLO") == 0) {
      printf("Received Hello message from client\n");
    } else {
      printf("Received unknown message from client: %s\n", buffer);
    }

    if (strcmp(buffer, "GOODBYE") == 0) {
      printf("Received Goodbye message from client\n");
      break;
    }

    if (write(client_sock, "Hello, client!", 13) < 0) {
      perror("write failed");
      break;
    }
  }

  close(client_sock);
  close(sock);

  return 0;
}