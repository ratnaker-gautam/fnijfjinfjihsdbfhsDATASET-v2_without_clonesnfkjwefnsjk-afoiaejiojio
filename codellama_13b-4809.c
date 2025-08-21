//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: minimalist
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <unistd.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>

  int main() {
      int sockfd, n;
      char recv_data[256];
      struct sockaddr_in serv_addr;

      // Creating socket file descriptor
      if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
          perror("socket failed");
          exit(1);
      }

      // Filling server information
      serv_addr.sin_family = AF_INET;
      serv_addr.sin_port = htons(25);
      if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) < 0) {
          perror("inet_pton failed");
          exit(1);
      }

      // Connecting to the server
      if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
          perror("connect failed");
          exit(1);
      }

      // Sending message to the server
      char *message = "Hello from client!";
      n = write(sockfd, message, strlen(message));
      if (n < 0) {
          perror("write failed");
          exit(1);
      }

      // Receiving response from the server
      n = read(sockfd, recv_data, 256);
      if (n < 0) {
          perror("read failed");
          exit(1);
      }
      printf("Received response: %s\n", recv_data);

      // Closing socket
      close(sockfd);
      return 0;
  }