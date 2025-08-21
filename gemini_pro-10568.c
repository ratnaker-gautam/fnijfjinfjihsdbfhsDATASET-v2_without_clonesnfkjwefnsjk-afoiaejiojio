//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// FTP commands
#define FTP_USER "USER"
#define FTP_PASS "PASS"
#define FTP_LIST  "LIST"
#define FTP_RETR  "RETR"
#define FTP_QUIT  "QUIT"

// FTP server information
#define FTP_HOST  "127.0.0.1"
#define FTP_PORT  21

// Buffer size
#define BUFFER_SIZE  1024

// Function prototypes
void ftp_connect(int *sock_fd);
void ftp_login(int sock_fd, char *user, char *pass);
void ftp_list(int sock_fd);
void ftp_retr(int sock_fd, char *file);
void ftp_quit(int sock_fd);

int main()
{
    int sock_fd;

    // Connect to the FTP server
    ftp_connect(&sock_fd);

    // Login to the FTP server
    ftp_login(sock_fd, "anonymous", "anonymous@example.com");

    // List the files in the current directory
    ftp_list(sock_fd);

    // Retrieve a file from the server
    ftp_retr(sock_fd, "file.txt");

    // Quit the FTP server
    ftp_quit(sock_fd);

    close(sock_fd);

    return 0;
}

void ftp_connect(int *sock_fd)
{
    struct sockaddr_in server_addr;

    // Create a socket
    *sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sock_fd == -1)
    {
        perror("socket");
        exit(1);
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(FTP_HOST);

    // Connect to the server
    if (connect(*sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        exit(1);
    }
}

void ftp_login(int sock_fd, char *user, char *pass)
{
    char buffer[BUFFER_SIZE];

    // Send the USER command
    sprintf(buffer, "%s %s\r\n", FTP_USER, user);
    if (send(sock_fd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the response from the server
    if (recv(sock_fd, buffer, BUFFER_SIZE, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Check if the login was successful
    if (strncmp(buffer, "331", 3) != 0)
    {
        fprintf(stderr, "Login failed: %s\n", buffer);
        exit(1);
    }

    // Send the PASS command
    sprintf(buffer, "%s %s\r\n", FTP_PASS, pass);
    if (send(sock_fd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the response from the server
    if (recv(sock_fd, buffer, BUFFER_SIZE, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Check if the login was successful
    if (strncmp(buffer, "230", 3) != 0)
    {
        fprintf(stderr, "Login failed: %s\n", buffer);
        exit(1);
    }
}

void ftp_list(int sock_fd)
{
    char buffer[BUFFER_SIZE];

    // Send the LIST command
    if (send(sock_fd, FTP_LIST "\r\n", strlen(FTP_LIST "\r\n"), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the response from the server
    while (recv(sock_fd, buffer, BUFFER_SIZE, 0) > 0)
    {
        printf("%s", buffer);
    }
}

void ftp_retr(int sock_fd, char *file)
{
    char buffer[BUFFER_SIZE];
    FILE *fp;

    // Send the RETR command
    sprintf(buffer, "%s %s\r\n", FTP_RETR, file);
    if (send(sock_fd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the response from the server
    if (recv(sock_fd, buffer, BUFFER_SIZE, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Check if the file transfer was successful
    if (strncmp(buffer, "150", 3) != 0)
    {
        fprintf(stderr, "File transfer failed: %s\n", buffer);
        exit(1);
    }

    // Open the file for writing
    fp = fopen(file, "wb");
    if (fp == NULL)
    {
        perror("fopen");
        exit(1);
    }

    // Receive the file data from the server
    while (recv(sock_fd, buffer, BUFFER_SIZE, 0) > 0)
    {
        fwrite(buffer, 1, BUFFER_SIZE, fp);
    }

    // Close the file
    fclose(fp);
}

void ftp_quit(int sock_fd)
{
    char buffer[BUFFER_SIZE];

    // Send the QUIT command
    if (send(sock_fd, FTP_QUIT "\r\n", strlen(FTP_QUIT "\r\n"), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the response from the server
    if (recv(sock_fd, buffer, BUFFER_SIZE, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Check if the quit was successful
    if (strncmp(buffer, "221", 3) != 0)
    {
        fprintf(stderr, "Quit failed: %s\n", buffer);
        exit(1);
    }
}