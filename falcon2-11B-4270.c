//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[256];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Fill in the structure with the right information
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*) &portno);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connected by %s\n", inet_ntoa(cli_addr.sin_addr));

        // Read from the socket
        int n = read(newsockfd, buf, 255);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("Received from client: %s\n", buf);

        // Send something back
        printf("Sending data to client...\n");
        send(newsockfd, "Welcome to the server", 16, 0);
        printf("Sent data to client.\n");

        // Close the connection
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}