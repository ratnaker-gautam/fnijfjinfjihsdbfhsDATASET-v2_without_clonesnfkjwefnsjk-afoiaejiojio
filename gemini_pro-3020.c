//GEMINI-pro DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>
#include <signal.h>

#define SERV_PORT 9877
#define SERV_IP "127.0.0.1"

// Let's make our program a bit cleaner by defining some macros
#define CHECK_ERROR(expr, msg) do { if (!(expr)) { perror(msg); exit(EXIT_FAILURE); } } while(0)
#define PERROR_AND_EXIT(msg) CHECK_ERROR(0, msg)

int main(int argc, char* argv[])
{
  printf("Greetings from the world of networking!\n");
  
  // Let's set up our trusty socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  CHECK_ERROR(sockfd != -1, "socket() failed");
  
  // Now, let's specify the address we want to connect to
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  
  serv_addr.sin_family = AF_INET;
  CHECK_ERROR(inet_pton(AF_INET, SERV_IP, &serv_addr.sin_addr) > 0, "inet_pton() failed");
  serv_addr.sin_port = htons(SERV_PORT);
  
  // Time to knock on the server's door and ask for a connection
  CHECK_ERROR(connect(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) != -1, "connect() failed");
  
  printf("Hooray! We're connected to the server at %s:%d\n", SERV_IP, SERV_PORT);
  
  // Let's exchange some secret messages with the server
  char buffer[1024];
  while (1)
  {
    printf("Enter a message for the server (or 'quit' to exit): ");
    fgets(buffer, sizeof(buffer), stdin);
    
    // Check if the user wants to quit
    if (strcmp(buffer, "quit\n") == 0)
    {
      printf("Goodbye! Have a pleasant day.\n");
      break;
    }
    
    // Send the message to the server
    ssize_t sent_bytes = send(sockfd, buffer, strlen(buffer), 0);
    CHECK_ERROR(sent_bytes > 0, "send() failed");
    
    // Wait for the server's response
    memset(buffer, 0, sizeof(buffer));
    ssize_t recv_bytes = recv(sockfd, buffer, sizeof(buffer), 0);
    CHECK_ERROR(recv_bytes > 0, "recv() failed");
    
    // Print the server's response
    printf("Server says: %s\n", buffer);
  }
  
  // We're done with the socket, so let's close it gracefully
  CHECK_ERROR(close(sockfd) != -1, "close() failed");
  
  return 0;
}