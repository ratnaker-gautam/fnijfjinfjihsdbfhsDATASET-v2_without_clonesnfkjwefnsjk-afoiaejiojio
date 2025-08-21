//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t addrlen;

    // Create a socket.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options.
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

    // Bind the socket to the port.
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    addrlen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen);
    if (newsockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive the data from the client.
    char buffer[1024] = {0};
    valread = read(newsockfd, buffer, 1024);
    if (valread == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Parse the data from the client.
    char *tokens[100];
    int num_tokens = 0;
    char *token = strtok(buffer, " ");
    while (token != NULL) {
        tokens[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, " ");
    }

    // Calculate the mean and standard deviation of the data.
    double mean = 0.0;
    double sum = 0.0;
    for (int i = 0; i < num_tokens; i++) {
        sum += atof(tokens[i]);
    }
    mean = sum / num_tokens;

    double stddev = 0.0;
    for (int i = 0; i < num_tokens; i++) {
        stddev += pow(atof(tokens[i]) - mean, 2);
    }
    stddev = sqrt(stddev / num_tokens);

    // Send the results to the client.
    char response[1024];
    sprintf(response, "Mean: %f\nStandard deviation: %f\n", mean, stddev);
    send(newsockfd, response, strlen(response), 0);

    // Close the new socket.
    close(newsockfd);

    // Close the socket.
    close(sockfd);

    return 0;
}