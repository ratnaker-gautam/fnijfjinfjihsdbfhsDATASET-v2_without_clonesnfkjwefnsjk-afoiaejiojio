//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: safe
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <unistd.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <sys/types.h>
  #include <sys/stat.h>
  #include <fcntl.h>
  #include <sys/mman.h>
  #include <errno.h>

  #define LIGHT_CONTROL_PORT 5000
  #define LIGHT_CONTROL_IP "192.168.1.100"

  int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;
    char buffer[256];
    int n, val;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
      perror("socket");
      exit(1);
    }

    // Initialize server address
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(LIGHT_CONTROL_PORT);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
      perror("bind");
      exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
      perror("listen");
      exit(1);
    }

    while (1) {
      // Accept incoming connection
      sin_size = sizeof(client_addr);
      new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &sin_size);
      if (new_fd == -1) {
        perror("accept");
        continue;
      }

      // Receive data from client
      n = read(new_fd, buffer, 255);
      if (n < 0) {
        perror("read");
        exit(1);
      }

      // Process data
      val = atoi(buffer);
      if (val < 0 || val > 100) {
        perror("Invalid value");
        exit(1);
      }

      // Send data to light control device
      // ...

      // Close connection
      close(new_fd);
    }

    return 0;
  }