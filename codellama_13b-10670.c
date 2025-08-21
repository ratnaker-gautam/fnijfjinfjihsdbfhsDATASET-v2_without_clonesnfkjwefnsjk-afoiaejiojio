//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: secure
/*
 * A simple web server that listens on a specific port and
 * responds with a static HTML page.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFSIZE 1024
#define HTML_FILE "index.html"

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;
    char buffer[BUFSIZE];
    int bytes_read;
    FILE *html_file;

    /* Create a socket for the server */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up the server address and bind the socket */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sockfd, 3) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    /* Open the HTML file and read it into a buffer */
    html_file = fopen(HTML_FILE, "r");
    if (html_file == NULL) {
        perror("ERROR opening HTML file");
        exit(1);
    }
    bytes_read = fread(buffer, sizeof(char), BUFSIZE, html_file);
    fclose(html_file);

    /* Loop forever, accepting and serving requests */
    while (1) {
        /* Accept an incoming connection */
        sin_size = sizeof(client_addr);
        new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &sin_size);
        if (new_fd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        /* Send the HTML file to the client */
        if (send(new_fd, buffer, bytes_read, 0) < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        /* Close the client connection and loop back to accept more */
        close(new_fd);
    }

    return 0;
}