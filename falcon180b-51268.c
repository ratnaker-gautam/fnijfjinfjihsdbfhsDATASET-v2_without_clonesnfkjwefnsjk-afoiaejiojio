//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[])
{
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_LINE];
    FILE *fp;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(1);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket to address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0)
    {
        perror("listen");
        exit(1);
    }

    // Accept a connection
    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen)) < 0)
    {
        perror("accept");
        exit(1);
    }

    // Get current time
    struct timeval tv;
    gettimeofday(&tv, NULL);

    // Create filename with current timestamp
    char filename[30];
    sprintf(filename, "client_%ld.txt", tv.tv_usec);

    // Open file for writing
    if ((fp = fopen(filename, "w")) == NULL)
    {
        perror("fopen");
        exit(1);
    }

    // Receive data from client and write to file
    while (TRUE)
    {
        memset(buffer, 0, MAX_LINE);
        if (recv(client_socket, buffer, MAX_LINE, 0) <= 0)
        {
            break;
        }
        fprintf(fp, "%s", buffer);
    }

    // Close file and socket
    fclose(fp);
    close(client_socket);

    return 0;
}