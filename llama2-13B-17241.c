//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define MAX_HOSTS 1000    // maximum number of hosts to scan
#define BUFFER_SIZE 1024  // buffer size for reading and writing

int main(void) {
  // initialize socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // set address family and socket type
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1024),  // use ephemeral port
    .sin_addr.s_addr = INADDR_ANY
  };

  // bind socket to any address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  // iterate over range of ports and hosts
  for (int port = 1024; port < PORT_RANGE; port++) {
    for (int i = 0; i < MAX_HOSTS; i++) {
      // construct server address and port
      struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = inet_addr("127.0.0.1")  // use local host
      };

      // establish connection to client
      int client_sock = connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
      if (client_sock < 0) {
        perror("connect() failed");
        continue;
      }

      // send greeting message
      char greeting[] = "Hello, client! I'm a C port scanner.";
      send(client_sock, greeting, strlen(greeting), 0);

      // receive response from client
      char buffer[BUFFER_SIZE];
      recv(client_sock, buffer, BUFFER_SIZE, 0);

      // print received message
      printf("Received message from client: %s\n", buffer);

      // close connection
      close(client_sock);
    }
  }

  // close listening socket
  close(sock);

  return 0;
}