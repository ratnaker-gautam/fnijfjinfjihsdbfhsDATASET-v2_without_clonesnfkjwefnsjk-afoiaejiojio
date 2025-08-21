//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTNAME_LEN 100 // maximum length of hostname

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set up the address structure
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0), // use any available port
    .sin_addr.s_addr = INADDR_ANY // any host
  };

  // bind the socket to the address structure
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // set up the listening socket
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  // loop through the range of ports and perform the scan
  for (int i = 1; i <= PORT_RANGE; i++) {
    // create a new socket for the scan
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket creation failed");
      exit(EXIT_FAILURE);
    }

    // set up the address structure for the scan
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };

    // connect to the target host and port
    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect failed");
      exit(EXIT_FAILURE);
    }

    // send a "hello" message to the target host
    char message[] = "Hello, my dear host!";
    send(client_sock, message, strlen(message), 0);

    // receive the response from the target host
    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);

    // print the response from the target host
    printf("Received message from %s: %s\n", inet_ntoa(client_addr.sin_addr), buffer);

    // close the socket and move on to the next port
    close(client_sock);
  }

  // close the listening socket
  close(sock);

  return 0;
}