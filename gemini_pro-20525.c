//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Romeo's QoS parameters
#define ROMEO_TOS_LOW     0x00
#define ROMEO_TOS_HIGH    0x10

// Juliet's QoS parameters
#define JULIET_TOS_LOW    0x00
#define JULIET_TOS_HIGH   0x20

// Network parameters
#define PORT             8080
#define BUFF_SIZE        1024

int main() {
  int romeo_sock, juliet_sock, tos;
  struct sockaddr_in romeo_addr, juliet_addr;

  // Romeo creates a socket with low QoS
  romeo_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (romeo_sock < 0) {
    perror("Romeo: Socket creation failed");
    return -1;
  }

  tos = ROMEO_TOS_LOW;
  if (setsockopt(romeo_sock, IPPROTO_IP, IP_TOS, &tos, sizeof(tos)) < 0) {
    perror("Romeo: Setsockopt failed");
    return -1;
  }

  // Romeo binds the socket to the port
  romeo_addr.sin_family      = AF_INET;
  romeo_addr.sin_addr.s_addr = INADDR_ANY;
  romeo_addr.sin_port        = htons(PORT);
  if (bind(romeo_sock, (struct sockaddr *) &romeo_addr, sizeof(romeo_addr)) < 0) {
    perror("Romeo: Bind failed");
    return -1;
  }

  // Romeo listens for Juliet's connection
  if (listen(romeo_sock, 5) < 0) {
    perror("Romeo: Listen failed");
    return -1;
  }

  // Juliet creates a socket with high QoS
  juliet_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (juliet_sock < 0) {
    perror("Juliet: Socket creation failed");
    return -1;
  }

  tos = JULIET_TOS_HIGH;
  if (setsockopt(juliet_sock, IPPROTO_IP, IP_TOS, &tos, sizeof(tos)) < 0) {
    perror("Juliet: Setsockopt failed");
    return -1;
  }

  // Juliet connects to Romeo's socket
  juliet_addr.sin_family      = AF_INET;
  juliet_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  juliet_addr.sin_port        = htons(PORT);
  if (connect(juliet_sock, (struct sockaddr *) &juliet_addr, sizeof(juliet_addr)) < 0) {
    perror("Juliet: Connect failed");
    return -1;
  }

  // Romeo accepts Juliet's connection
  socklen_t addr_len = sizeof(juliet_addr);
  int conn_sock = accept(romeo_sock, (struct sockaddr *) &juliet_addr, &addr_len);
  if (conn_sock < 0) {
    perror("Romeo: Accept failed");
    return -1;
  }

  // Romeo and Juliet exchange vows
  char* romeo_vow = "My dearest Juliet, I love thee more than words can say";
  char* juliet_vow = "My Romeo, I love thee with all my heart";
  send(conn_sock, romeo_vow, strlen(romeo_vow), 0);
  recv(conn_sock, juliet_vow, strlen(juliet_vow), 0);

  // Romeo and Juliet live happily ever after
  close(romeo_sock);
  close(juliet_sock);
  close(conn_sock);

  return 0;
}