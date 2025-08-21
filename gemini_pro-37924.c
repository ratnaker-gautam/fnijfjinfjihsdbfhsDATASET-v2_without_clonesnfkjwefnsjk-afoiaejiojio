//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <unistd.h>

#define POP3_PORT 110
#define MAX_LINE_LEN 1024

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <server> <username> [<password>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Get the server address and port
  struct sockaddr_in server_addr;
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) == -1) {
    perror("Invalid server address");
    return EXIT_FAILURE;
  }
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Could not create socket");
    return EXIT_FAILURE;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Could not connect to server");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Send the USER command
  char buf[MAX_LINE_LEN];
  snprintf(buf, MAX_LINE_LEN, "USER %s\r\n", argv[2]);
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("Could not send USER command");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Receive the response
  if (recv(sockfd, buf, MAX_LINE_LEN, 0) == -1) {
    perror("Could not receive response to USER command");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Check the response
  if (strncmp(buf, "+OK", 3) != 0) {
    fprintf(stderr, "Invalid response to USER command: %s", buf);
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Send the PASS command
  if (argc >= 4) {
    snprintf(buf, MAX_LINE_LEN, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
      perror("Could not send PASS command");
      close(sockfd);
      return EXIT_FAILURE;
    }

    // Receive the response
    if (recv(sockfd, buf, MAX_LINE_LEN, 0) == -1) {
      perror("Could not receive response to PASS command");
      close(sockfd);
      return EXIT_FAILURE;
    }

    // Check the response
    if (strncmp(buf, "+OK", 3) != 0) {
      fprintf(stderr, "Invalid response to PASS command: %s", buf);
      close(sockfd);
      return EXIT_FAILURE;
    }
  }

  // Send the LIST command
  snprintf(buf, MAX_LINE_LEN, "LIST\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("Could not send LIST command");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Receive the response
  if (recv(sockfd, buf, MAX_LINE_LEN, 0) == -1) {
    perror("Could not receive response to LIST command");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Check the response
  if (strncmp(buf, "+OK", 3) != 0) {
    fprintf(stderr, "Invalid response to LIST command: %s", buf);
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Print the list of messages
  printf("Messages:\n");
  while (recv(sockfd, buf, MAX_LINE_LEN, 0) > 0) {
    if (strncmp(buf, ".", 1) == 0) {
      break;
    }
    printf("%s", buf);
  }

  // Send the QUIT command
  snprintf(buf, MAX_LINE_LEN, "QUIT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("Could not send QUIT command");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}