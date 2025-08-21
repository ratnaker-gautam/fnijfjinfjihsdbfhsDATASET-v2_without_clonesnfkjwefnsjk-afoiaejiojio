//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: Donald Knuth
/*
 * ftp_client.c
 *
 * A simple FTP client program in the style of Donald Knuth.
 *
 * Usage: ./ftp_client <hostname> <username> <password> <file>
 *
 * The program will connect to the FTP server at <hostname>, log in with
 * <username> and <password>, and retrieve the file at <file>.
 *
 * The program will print the file to stdout.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 5) {
    printf("Usage: %s <hostname> <username> <password> <file>\n", argv[0]);
    exit(1);
  }

  char *hostname = argv[1];
  char *username = argv[2];
  char *password = argv[3];
  char *file = argv[4];

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Set up address structure
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(21);
  if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  // Connect to server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Login to server
  char buf[MAX_BUF_SIZE];
  sprintf(buf, "USER %s\r\n", username);
  write(sock, buf, strlen(buf));
  read(sock, buf, MAX_BUF_SIZE);
  sprintf(buf, "PASS %s\r\n", password);
  write(sock, buf, strlen(buf));
  read(sock, buf, MAX_BUF_SIZE);

  // Retrieve file
  sprintf(buf, "RETR %s\r\n", file);
  write(sock, buf, strlen(buf));
  read(sock, buf, MAX_BUF_SIZE);

  // Print file to stdout
  printf("%s", buf);

  // Close socket
  close(sock);

  return 0;
}