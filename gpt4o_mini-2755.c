//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "pop.example.com"
#define PORT 110
#define BUFFER_SIZE 1024

void print_welcome_message() {
    printf("========================================\n");
    printf("  Welcome to the Exciting C Email Client!\n");
    printf("========================================\n");
}

void connect_to_server(int *sock) {
    struct sockaddr_in server_addr;
    
    // Creating socket
    if ((*sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }
    
    // Filling server information
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_port = htons(PORT); // Port number

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
       perror("Invalid address/ Address not supported");
       exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(*sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }
}

void read_response(int sock) {
    char buffer[BUFFER_SIZE] = {0};
    int valread = read(sock, buffer, BUFFER_SIZE);
    if (valread < 0) {
        perror("Error reading from server");
        return;
    }
    printf("Server response: %s\n", buffer);
}

void send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
    printf("Sent: %s", command);
    read_response(sock);
}

void fetch_emails(int sock) {
    send_command(sock, "USER your_username\r\n");
    send_command(sock, "PASS your_password\r\n");
    
    // Requesting email list
    send_command(sock, "LIST\r\n");

    // Fetching each email
    send_command(sock, "RETR 1\r\n"); // Modify index to fetch different emails

    // Cleanup
    send_command(sock, "QUIT\r\n");
}

int main() {
    int sock;
    print_welcome_message();
    connect_to_server(&sock);
    fetch_emails(sock);
    close(sock);
    return 0;
}