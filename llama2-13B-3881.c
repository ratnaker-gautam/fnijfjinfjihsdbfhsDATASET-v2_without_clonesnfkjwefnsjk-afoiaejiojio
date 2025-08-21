//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOST_LEN 64    // maximum length of hostname

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(0); // start with port 0
  inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr); // use local host

  // loop through the port range
  for (int port = 1; port <= PORT_RANGE; port++) {
    // create a socket and bind it to the current port
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket creation failed");
      exit(EXIT_FAILURE);
    }
    bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // listen for incoming connections
    listen(sock, 1);

    // accept an incoming connection
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    int client_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (client_sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // read the client's IP address and port number
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &cli_addr.sin_addr, client_ip, sizeof(client_ip));
    int client_port = ntohs(cli_addr.sin_port);

    // print the client's IP address and port number
    printf("Client connected from %s port %d\n", client_ip, client_port);

    // close the client socket
    close(client_sock);
  }

  // close the server socket
  close(sock);

  return 0;
}