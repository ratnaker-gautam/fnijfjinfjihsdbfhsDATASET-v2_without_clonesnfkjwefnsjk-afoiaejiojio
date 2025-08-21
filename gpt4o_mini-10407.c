//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define SERVER_ADDRESS "ftp.example.com"

void noble_notify(char* message) {
    printf("** A message from the Royal Court: %s **\n", message);
}

void villain_read(char* buffer, int size) {
    int bytes_read = 0;
    while ((bytes_read < size) && (buffer[bytes_read] != '\0')) {
        bytes_read++;
    }
    buffer[bytes_read] = '\0';
}

void establish_connection(int* sockfd, struct sockaddr_in* server) {
    noble_notify("Summoning the knight to establish a connection to the FTP server.");
    
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Alas! The knight has failed to draw his sword (socket creation failed)");
        exit(EXIT_FAILURE);
    }

    server->sin_family = AF_INET;
    server->sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server->sin_addr);

    if (connect(*sockfd, (struct sockaddr *)server, sizeof(*server)) < 0) {
        perror("The connection to the castle was thwarted (connection failed)");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }

    noble_notify("A connection has been forged with the FTP server!");
}

void send_command(int sockfd, const char* command) {
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "\r\n", 2, 0);
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    villain_read(buffer, BUFFER_SIZE);
    printf("** The server hath replied: %s **\n", buffer);
}

void ftp_login(int sockfd) {
    noble_notify("The knight approaches the FTP server to present his credentials!");
    
    char username[100] = "YourNobleUser";
    char password[100] = "YourSecretPass";

    char command[200];

    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    receive_response(sockfd);
}

void list_directory(int sockfd) {
    noble_notify("The noble knight seeks to uncover the treasures within the directory!");

    send_command(sockfd, "PASV");
    receive_response(sockfd);

    // Assuming passive mode is set and receiving data; more implementation needed
    send_command(sockfd, "LIST");
    receive_response(sockfd);
}

void download_file(int sockfd, const char* filename) {
    noble_notify("The knight embarks on a quest to retrieve a file!");

    char command[200];
    snprintf(command, sizeof(command), "RETR %s", filename);
    send_command(sockfd, command);
    receive_response(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server;

    establish_connection(&sockfd, &server);
    ftp_login(sockfd);
    list_directory(sockfd);

    // Replace "example.txt" with desired file
    download_file(sockfd, "example.txt");

    close(sockfd);
    noble_notify("The noble quest is complete, and the knight returns victorious!");

    return 0;
}