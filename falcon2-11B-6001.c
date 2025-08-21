//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: asynchronous
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Function to check whether an IP address is in a given range
int isInRange(const char *ip, const char *range) {
    struct addrinfo hints, *res;
    struct addrinfo *ai;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;

    int s = getaddrinfo(ip, NULL, &hints, &res);
    if (s!= 0) {
        return s;
    }

    for (ai = res; ai!= NULL; ai = ai->ai_next) {
        if (strstr(ai->ai_addr->sa_data, range)) {
            return 1;
        }
    }

    freeaddrinfo(res);
    return 0;
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    int optval = 1;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Enable re-use of the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof optval) < 0) {
        perror("ERROR setting SO_REUSEADDR");
        exit(1);
    }

    // Bind the socket to a specific port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(80);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    // Accept a connection
    portno = 0;
    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_port = 0;
        n = sizeof(cli_addr);

        if ((sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &n)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Close the connection
        close(sockfd);
    }

    return 0;
}