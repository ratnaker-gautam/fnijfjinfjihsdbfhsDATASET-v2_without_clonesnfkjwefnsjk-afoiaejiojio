//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

int main(int argc, char *argv[]) {
  // Enter the maze of IP addresses
  char *ip_list[] = {"1.1.1.1", "8.8.8.8", "208.67.222.222", "208.67.220.220", "1.0.0.1"};
  int num_ips = sizeof(ip_list) / sizeof(char *);

  // Initialize the socket
  int sockfd;
  struct sockaddr_in servaddr;
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Loop through the labyrinth of IP addresses
  for (int i = 0; i < num_ips; i++) {
    bzero(&servaddr, sizeof(servaddr));

    // Navigate to the port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);

    // Convert the IP address to a network-understandable format
    if (inet_pton(AF_INET, ip_list[i], &servaddr.sin_addr) <= 0) {
      perror("Invalid IP address");
      exit(EXIT_FAILURE);
    }

    // Attempt to connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
      perror("Connection failed");
      continue;
    }

    // Send a heartbeat
    char request[] = "GET / HTTP/1.1\r\nHost: "
                     "google.com\r\nConnection: "
                     "close\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
      perror("Send failed");
      exit(EXIT_FAILURE);
    }

    // Receive the response
    char response[1024];
    if (recv(sockfd, response, 1024, 0) < 0) {
      perror("Receive failed");
      exit(EXIT_FAILURE);
    }

    // Check if the server is up
    if (strstr(response, "200 OK") != NULL) {
      printf("Server %s is up\n", ip_list[i]);
    } else {
      printf("Server %s is down\n", ip_list[i]);
    }

    // Close the connection
    close(sockfd);
  }

  return 0;
}