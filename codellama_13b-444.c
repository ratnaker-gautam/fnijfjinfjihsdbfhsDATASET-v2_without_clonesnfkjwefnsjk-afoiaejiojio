//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: unmistakable
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>

    #define FTP_PORT 21
    #define MAX_BUF 1024

    int main(int argc, char *argv[]) {
        // Check if the user has entered the IP address and file name
        if (argc != 3) {
            fprintf(stderr, "Usage: %s <IP address> <file name>\n", argv[0]);
            return 1;
        }

        // Parse the IP address and file name
        char *ip_addr = argv[1];
        char *file_name = argv[2];

        // Create a socket
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock == -1) {
            perror("socket");
            return 1;
        }

        // Set up the server address
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(FTP_PORT);
        server_addr.sin_addr.s_addr = inet_addr(ip_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            return 1;
        }

        // Send the file name to the server
        char buf[MAX_BUF];
        sprintf(buf, "NLST %s", file_name);
        if (send(sock, buf, strlen(buf), 0) == -1) {
            perror("send");
            return 1;
        }

        // Receive the file list from the server
        if (recv(sock, buf, MAX_BUF, 0) == -1) {
            perror("recv");
            return 1;
        }

        // Print the file list
        printf("%s\n", buf);

        // Close the socket
        close(sock);

        return 0;
    }