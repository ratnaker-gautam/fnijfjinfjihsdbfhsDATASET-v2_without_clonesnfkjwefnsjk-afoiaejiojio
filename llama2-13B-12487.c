//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define IPADDR "192.168.1.100"

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, IPADDR, &server_addr.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 1) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      exit(1);
    }

    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    getsockname(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);
    printf("Client connecting from IP %s, port %d...\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buffer[1024];
    recvfrom(client_sock, buffer, 1024, 0, NULL, NULL);
    printf("Received message from client: %s\n", buffer);

    sendto(sock, "Hello, client!", 13, 0, (struct sockaddr *)&client_addr,
           client_addr_len);

    close(client_sock);
  }

  close(sock);
  return 0;
}