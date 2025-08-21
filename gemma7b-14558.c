//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Ken Thompson
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define MAX_PINGS 10

int main()
{
  int sockfd, sd, i, n, ping_num = 0;
  struct sockaddr_in serv_addr;
  char buffer[1024], ping_msg[1024] = "PING!";

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
  if (sockfd < 0)
  {
    perror("Error creating socket");
    return 1;
  }

  // Set up the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(6);
  serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Send and receive ping messages
  for (i = 0; i < MAX_PINGS; i++)
  {
    // Send the ping message
    n = sendto(sockfd, ping_msg, sizeof(ping_msg), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (n < 0)
    {
      perror("Error sending ping message");
      return 1;
    }

    // Receive the ping response
    n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&serv_addr, NULL);
    if (n < 0)
    {
      perror("Error receiving ping response");
      return 1;
    }

    // Print the ping response
    printf("Ping response: %s\n", buffer);

    // Increment the ping number
    ping_num++;
  }

  // Close the socket
  close(sockfd);

  // Print the number of pings
  printf("Number of pings: %d\n", ping_num);

  return 0;
}