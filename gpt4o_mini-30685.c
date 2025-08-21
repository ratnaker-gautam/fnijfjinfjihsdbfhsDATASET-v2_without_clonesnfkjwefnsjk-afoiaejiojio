//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define FTP_PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    if (send(sockfd, command, strlen(command), 0) < 0) {
        error("Failed to send command");
    }
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    
    if (recv(sockfd, buffer, sizeof(buffer)-1, 0) < 0) {
        error("Failed to receive response");
    }
    
    printf("%s", buffer);
}

int open_connection(const char *host) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Unable to create socket");
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address");
    }
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }
    
    return sockfd;
}

void ftp_login(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sockfd, command);
    receive_response(sockfd);
    
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sockfd, command);
    receive_response(sockfd);
}

void ftp_list_files(int sockfd) {
    char command[] = "PASV\r\n";
    send_command(sockfd, command);
    receive_response(sockfd);
    
    // Here we would typically parse the response to get the data connection address,
    // but for the sake of brevity, we construct a passive data connection.
    // Assuming client opens a listening port for simplicity.
    int data_sock = open_connection("127.0.0.1");  // Placeholder for actual server response
    
    send_command(sockfd, "LIST\r\n");
    receive_response(sockfd);
    
    close(data_sock);
}

void ftp_quit(int sockfd) {
    send_command(sockfd, "QUIT\r\n");
    receive_response(sockfd);
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <username> <password>\n", argv[0]);
        exit(1);
    }
    
    const char *host = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    printf("Sherlock: Aha! It appears we are to embark on an FTP investigation!\n");
    
    int sockfd = open_connection(host);
    printf("Sherlock: Successfully connected to %s through port %d\n", host, FTP_PORT);
    
    receive_response(sockfd);
    
    ftp_login(sockfd, username, password);
    printf("Sherlock: Logged in with the name of %s\n", username);
    
    ftp_list_files(sockfd);
    printf("Sherlock: Matter resolved. Files have been listed with utmost precision!\n");

    ftp_quit(sockfd);
    printf("Sherlock: Our discourse with the FTP server has concluded!\n");
    
    return 0;
}