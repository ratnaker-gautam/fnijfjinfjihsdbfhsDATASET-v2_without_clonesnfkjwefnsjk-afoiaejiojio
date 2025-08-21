//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 3490 // Yay, it's a port!
#define MAXDATASIZE 100 // Let's keep it short and sweet

// Some cheerful colors for our messages
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define RESET "\x1b[0m"

int main() {
    // Create a socket, like a door to the network
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror(RED "Oops, couldn't open the door!" RESET);
        exit(EXIT_FAILURE);
    }

    // Set up the server's address, like a house address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server, like ringing the doorbell
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror(RED "Oops, couldn't ring the doorbell!" RESET);
        exit(EXIT_FAILURE);
    }

    // Send a cheerful message, like a bouquet of flowers
    char *message = "Hello from the cheerful client!";
    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror(RED "Oops, couldn't send the bouquet!" RESET);
        exit(EXIT_FAILURE);
    }

    // Receive a response, like opening a letter
    char buffer[MAXDATASIZE];
    memset(buffer, 0, MAXDATASIZE);
    int num_bytes_received = recv(sockfd, buffer, MAXDATASIZE - 1, 0);
    if (num_bytes_received == -1) {
        perror(RED "Oops, couldn't open the letter!" RESET);
        exit(EXIT_FAILURE);
    }

    // Print the response, like reading the letter aloud
    printf(GREEN "%s" RESET, buffer);

    // Close the socket, like locking the door
    close(sockfd);

    return EXIT_SUCCESS;
}