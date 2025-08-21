//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 2048
#define HTML_HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define CYBERPUNK_PAGE "<html><head><title>Cyberpunk Web Server</title></head>\
<body style='background-color:black;color:cyan;text-align:center;'>\
<h1>Welcome to the Neon Abyss</h1>\
<p>You've connected to the Cyberpunk Web Server!</p>\
<p>This server is a gateway to the future.</p>\
<p>Time is just a construct.”</p>\
<img src='https://upload.wikimedia.org/wikipedia/commons/thumb/f/fa/Neon_synthesis_HKG_36_Synthwave_art.jpg/640px-Neon_synthesis_HKG_36_Synthwave_art.jpg' style='width:100%;height:auto;'>\
</body></html>"

void neon_fog(int sockfd);
void handle_client(int sockfd);
int create_server_socket();

int main() {
    int server_fd = create_server_socket();

    printf("✦ Connecting to the neon grid... Listening on port %d ✦\n", PORT);

    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        int client_socket = accept(server_fd, (struct sockaddr*)&client_address, &client_len);
        
        if (client_socket < 0) {
            perror("✦ Error accepting client connection ✦");
            continue;
        }

        neon_fog(client_socket);
        close(client_socket);
    }

    close(server_fd);
    return 0;
}

int create_server_socket() {
    int server_fd;
    struct sockaddr_in server_address;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("✦ Failed to create socket!");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("✦ Binding error ✦");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) < 0) {
        perror("✦ Error in listen ✦");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

void neon_fog(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    read(sockfd, buffer, BUFFER_SIZE);
    
    // Display incoming request on console (like a hacker's terminal)
    printf("✦ Received request:\n%s\n", buffer);

    // Craft and send the response
    write(sockfd, HTML_HEADER, strlen(HTML_HEADER));
    write(sockfd, CYBERPUNK_PAGE, strlen(CYBERPUNK_PAGE));
    
    printf("✦ Response sent to the client ✦\n");
}