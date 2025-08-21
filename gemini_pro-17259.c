//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

// Cheerful error handling
#define CHECK(x) if (!(x)) { perror(#x); exit(1); }

// Cheerful port number
#define PORT 9001

// Cheerful socket
int sockfd;

// Cheerful buffer
char buffer[1024];

// Cheerful server address
struct sockaddr_in servaddr;

// Cheerful main function
int main() {
    // Initialize cheerful socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    CHECK(sockfd >= 0);

    // Initialize cheerful server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Connect to cheerful server
    CHECK(connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) >= 0);

    // Send cheerful message to server
    strcpy(buffer, "Hello, cheerful server!");
    CHECK(send(sockfd, buffer, strlen(buffer), 0) >= 0);

    // Receive cheerful message from server
    CHECK(recv(sockfd, buffer, sizeof(buffer), 0) >= 0);
    printf("%s\n", buffer);

    // Close cheerful socket
    CHECK(close(sockfd) >= 0);

    return 0;
}