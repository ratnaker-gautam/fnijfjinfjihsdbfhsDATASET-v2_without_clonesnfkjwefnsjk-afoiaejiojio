//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Socket creation failed");
        return 1;
    }
    
    // Create socket structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Connect to server
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        return 1;
    }
    
    // Send email
    char email[256] = "Subject: Test Email\nTo: receiver@example.com\nFrom: sender@example.com\n\nThis is a test email.\n";
    int num_sent = send(socket_fd, email, strlen(email), 0);
    if (num_sent == -1) {
        perror("Email sending failed");
        return 1;
    }
    
    // Receive response
    char response[1024];
    int num_recv = recv(socket_fd, response, sizeof(response), 0);
    if (num_recv == -1) {
        perror("Response receiving failed");
        return 1;
    }
    
    // Print response
    printf("Received response: %s\n", response);
    
    // Clean up
    close(socket_fd);
    
    return 0;
}