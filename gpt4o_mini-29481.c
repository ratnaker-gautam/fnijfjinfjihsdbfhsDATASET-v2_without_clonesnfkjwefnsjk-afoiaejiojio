//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10
#define MAX_URL_LEN 256

void display_banner() {
    printf("  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n");
    printf("  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⡤⠖⠛⠉⠉⠙⠒⠒⠄⢀⣀⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀\n");
    printf("  ⠀⠀⠀⠀⠀⠀⠀⠀⣠⠊⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠙⠢⣄⠀⠀⠀⠀⠀⠀\n");
    printf("  ⠀⢀⣠⠄⢀⡤⠔⠊⠉⠀⠀⢀⣴⣶⡟⣠⣤⣤⣤⣀⠀⠀⠀⠀⠀⠀⠈⢣⠀⠀⠀⠀\n");
    printf("  ⣴⠟⠁⣡⠞⠁⠀⠀⠀⠀⢠⡟⠉⠉⠉⣭⣭⡉⠉⠙⢷⡀⠀⠀⠀⠀⠀⠀⠑⡄⠀⠀\n");
    printf("  ⡯⠒⠋⠁⠀⠀⠀⠀⠀⢀⡏⠀⠀⠀⠀⠙⠿⠟⠀⠀⠀⢻⠀⢀⠀⠀⠀⠀⠀⠀⠙⡄\n");
    printf("  ⡇⠀⠀⠀⠀⠀⠀⠀⠀⡾⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⠴⠋⠀⠀⠀⠀⠀⠀⠀⠹\n");
    printf("  ⡇⠀⠀⠀⠀⠀⣠⠖⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡾⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇\n");
    printf("  ⣿⡄⠀⠀⠀⡰⠁⠀⠀⣀⣤⣴⣦⡶⡖⢻⡶⢤⣤⡀⠀⢹⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇\n");
    printf("  ⣵⠧⣄⡜⡄⠁⠀⢀⠞⠁⠀⠀⠀⠈⢹⠈⡇⠀⠀⠀⠀⣸⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇\n");
    printf("  ⡇⠀⠀⠈⠑⠒⠊⠁⠀⠀⠀⠀⠀⠐⠋⠁⠒⠒⠀⠒⠚⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁\n");
    printf("Proxy of the Medieval Kingdom\n");
    printf("Listen ye, to the whispers of the internet!\n");
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char target_url[MAX_URL_LEN];
    
    // Read the request from the client knight
    int read_size = read(client_socket, buffer, sizeof(buffer));

    if (read_size < 0) {
        perror("Error reading request");
        close(client_socket);
        return;
    }

    // Parse the target URL from the request (simplistic)
    sscanf(buffer, "GET http://%s", target_url);

    // Print the message of the target URL
    printf("The knight hath requested to access: %s\n", target_url);
    
    // Establish a connection to the target URL's host
    int server_socket;
    struct sockaddr_in server_addr;
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, target_url, &server_addr.sin_addr);
    
    // Connect to the host server of the noble URL
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Couldn't connect to the majestic server");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Send the original request to the target server
    send(server_socket, buffer, read_size, 0);
    
    // Receive the response from the grand server
    while ((read_size = read(server_socket, buffer, sizeof(buffer))) > 0) {
        send(client_socket, buffer, read_size, 0);
    }

    // Close the sockets after the task is done
    close(server_socket);
    close(client_socket);
}

int main() {
    display_banner();

    int master_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create the noble socket to serve ye faithful knights
    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket < 0) {
        perror("Behold! A socket error hath occurred!");
        exit(EXIT_FAILURE);
    }

    // Prepare server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket to the noble port
    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("The binding of the socket hath failed!");
        close(master_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for the pleas of assistance
    if (listen(master_socket, BACKLOG) < 0) {
        perror("The kingdom cannot listen!");
        close(master_socket);
        exit(EXIT_FAILURE);
    }

    printf("The Proxy hath been summoned! Waiting for knights...\n");
    
    // Accept the requests of knights
    while ((client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &client_addr_len)) >= 0) {
        printf("A knight hath arrived!\n");
        handle_client(client_socket);
    }

    // If the quest meets a dire end
    perror("The Proxy hath fallen!");
    close(master_socket);
    return 0;
}