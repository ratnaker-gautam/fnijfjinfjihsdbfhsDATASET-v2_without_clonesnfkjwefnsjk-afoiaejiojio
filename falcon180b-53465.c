//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE 500

int main(int argc, char *argv[])
{
    int sock = 0;
    struct sockaddr_in server;
    char hostname[50] = "localhost";
    char buffer[MAX_LINE];
    int bytes_received = 0;
    int bytes_sent = 0;
    int response_code = 0;
    
    printf("FTP Client\n");
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sock == -1)
    {
        printf("Error: Could not create socket.\n");
        return 0;
    }
    
    memset(&server, 0, sizeof(server));
    
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(hostname);
    
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        printf("Error: Could not connect to server.\n");
        return 0;
    }
    
    printf("Connected to server.\n");
    
    while (1)
    {
        memset(buffer, 0, MAX_LINE);
        printf("Enter command: ");
        fgets(buffer, MAX_LINE, stdin);
        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        
        if (bytes_sent == -1)
        {
            printf("Error: Could not send command.\n");
            return 0;
        }
        
        bytes_received = recv(sock, buffer, MAX_LINE, 0);
        
        if (bytes_received == -1)
        {
            printf("Error: Could not receive response.\n");
            return 0;
        }
        
        printf("Response: %s", buffer);
        
        if (strstr(buffer, "220")!= NULL)
        {
            printf("Connected to server.\n");
        }
        else if (strstr(buffer, "331")!= NULL)
        {
            printf("Enter username: ");
            fgets(buffer, MAX_LINE, stdin);
            bytes_sent = send(sock, buffer, strlen(buffer), 0);
            
            if (bytes_sent == -1)
            {
                printf("Error: Could not send username.\n");
                return 0;
            }
            
            bytes_received = recv(sock, buffer, MAX_LINE, 0);
            
            if (bytes_received == -1)
            {
                printf("Error: Could not receive response.\n");
                return 0;
            }
            
            printf("Response: %s", buffer);
            
            if (strstr(buffer, "230")!= NULL)
            {
                printf("Logged in successfully.\n");
            }
            else
            {
                printf("Login failed.\n");
            }
        }
        else if (strstr(buffer, "550")!= NULL)
        {
            printf("File not found.\n");
        }
        else if (strstr(buffer, "226")!= NULL)
        {
            printf("File transfer complete.\n");
        }
        else if (strstr(buffer, "425")!= NULL)
        {
            printf("Error: Could not connect to data port.\n");
        }
        else if (strstr(buffer, "500")!= NULL)
        {
            printf("Error: Could not understand command.\n");
        }
        else if (strstr(buffer, "530")!= NULL)
        {
            printf("Error: Login failed.\n");
        }
    }
    
    close(sock);
    
    return 0;
}