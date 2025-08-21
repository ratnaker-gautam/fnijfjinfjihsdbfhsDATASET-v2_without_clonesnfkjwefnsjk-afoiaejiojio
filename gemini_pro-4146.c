//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Bewitching port number
#define PORT 8080

// Path to the enchanting HTML file
#define HTML_FILE "index.html"

// Captivating HTTP response
const char *HTTP_RESPONSE =
"HTTP/1.1 200 OK\r\n"
"Content-Type: text/html\r\n"
"\r\n";

int main(int argc, char *argv[]) {

    // Create a charming socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a thrilling address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Prepare the server to listen for enchanted requests
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Awaiting ethereal connections on port %d...\n", PORT);

    // Infinite loop to handle incoming requests
    while (1) {

        // Await a captivating connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Read the client's alluring request
        char request[1024];
        int bytes_read = recv(client_fd, request, sizeof(request), 0);
        if (bytes_read < 0) {
            perror("recv");
            close(client_fd);
            continue;
        }
        printf("Received request:\n%s\n", request);

        // Craft a mesmerizing response
        char response[1024];
        strcpy(response, HTTP_RESPONSE);
        FILE *html_file = fopen(HTML_FILE, "r");
        if (html_file == NULL) {
            perror("fopen");
            close(client_fd);
            continue;
        }
        while (fgets(response + strlen(response), sizeof(response) - strlen(response), html_file) != NULL) {
            ;
        }
        fclose(html_file);

        // Send the enchanting response
        if (send(client_fd, response, strlen(response), 0) < 0) {
            perror("send");
        }

        // Close the connection gracefully
        close(client_fd);
    }

    // End the server's enchanting journey
    close(server_fd);

    return 0;
}