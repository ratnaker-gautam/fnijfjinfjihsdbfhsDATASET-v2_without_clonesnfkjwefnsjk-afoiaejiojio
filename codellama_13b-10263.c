//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <sys/socket.h>
  #include <arpa/inet.h>
  #include <netinet/in.h>

  #define PORT 8080
  #define BUFSIZE 1024

  int main(int argc, char *argv[]) {
      int sockfd, new_fd;
      struct sockaddr_in serv_addr, cli_addr;
      socklen_t cli_len = sizeof(cli_addr);
      char buffer[BUFSIZE];

      // Create socket
      sockfd = socket(AF_INET, SOCK_STREAM, 0);
      if (sockfd == -1) {
          perror("socket");
          exit(1);
      }

      // Set up server address
      memset(&serv_addr, 0, sizeof(serv_addr));
      serv_addr.sin_family = AF_INET;
      serv_addr.sin_addr.s_addr = INADDR_ANY;
      serv_addr.sin_port = htons(PORT);

      // Bind socket to address
      if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
          perror("bind");
          exit(1);
      }

      // Listen for connections
      if (listen(sockfd, 3) < 0) {
          perror("listen");
          exit(1);
      }

      // Accept connections
      new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
      if (new_fd < 0) {
          perror("accept");
          exit(1);
      }

      // Read from client
      read(new_fd, buffer, BUFSIZE);
      printf("Client: %s\n", buffer);

      // Send response to client
      strcpy(buffer, "Hello, client!");
      write(new_fd, buffer, BUFSIZE);

      // Close connection
      close(new_fd);

      return 0;
  }