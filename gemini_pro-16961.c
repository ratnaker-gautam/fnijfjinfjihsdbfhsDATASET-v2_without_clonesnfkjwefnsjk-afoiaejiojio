//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>

int main(int argc, char **argv)
{
    int sd, client_sd;
    struct sockaddr_in serv_addr, client_addr;
    char buf[1024];
    int port = 8080;

    // Create a socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(port);

    // Bind the socket to the server address
    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    while (1)
    {
        // Accept an incoming connection
        socklen_t client_addr_len = sizeof(client_addr);
        client_sd = accept(sd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sd == -1) {
            perror("accept");
            continue;
        }
      
        // Read the request from the client
        memset(buf, 0, sizeof(buf));
        int n = read(client_sd, buf, sizeof(buf));
        if (n == -1) {
            perror("read");
            close(client_sd);
            continue;
        }

        // The actual HTTP server's response is created in "response"
        char response[] = "HTTP/1.1 200 OK\r\n"
                           "Content-Type: text/html\r\n"
                           "\r\n"
                           "<html>\n"
                           "<head>\n"
                           "<title>My Simple Web Server</title>\n"
                           "</head>\n"
                           "<body>\n"
                           "<h1>Welcome to my simple web server!</h1>\n"
                           "</body>\n"
                           "</html>\n";

        // Send the response to the client 
        if (write(client_sd, response, strlen(response)) == -1) {
            perror("write");
            close(client_sd);
            continue;
        }
      
        // Close the client connection
        close(client_sd);
    }

    // Close the server socket
    close(sd);

    return EXIT_SUCCESS;
}