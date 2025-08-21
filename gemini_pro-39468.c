//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Claude Shannon
//Claude Shannon's POP3 Client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

//POP3 Server Address
#define POP3_SERVER "pop.server.com"

//POP3 Server Port
#define POP3_PORT 110

//Receive Buffer Size
#define BUFSIZE 1024

//Main Function
int main(int argc, char *argv[])
{
    //Socket Descriptor
    int sock;
    
    //Server Address Structure
    struct sockaddr_in serverAddr;
    
    //Buffer for Receiving Data
    char buf[BUFSIZE];
    
    //Check if Username and Password are Provided
    if (argc < 3)
    {
        printf("Usage: %s <username> <password>\n", argv[0]);
        exit(1);
    }
    
    //Create a TCP Socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        exit(2);
    }
    
    //Set Server Address Structure
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(POP3_PORT);
    serverAddr.sin_addr.s_addr = inet_addr(POP3_SERVER);
    
    //Connect to POP3 Server
    if (connect(sock, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("connect");
        exit(3);
    }
    
    //Receive Welcome Message
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Send USER Command
    sprintf(buf, "USER %s\r\n", argv[1]);
    send(sock, buf, strlen(buf), 0);
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Send PASS Command
    sprintf(buf, "PASS %s\r\n", argv[2]);
    send(sock, buf, strlen(buf), 0);
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Send STAT Command
    sprintf(buf, "STAT\r\n");
    send(sock, buf, strlen(buf), 0);
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Send LIST Command
    sprintf(buf, "LIST\r\n");
    send(sock, buf, strlen(buf), 0);
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Send QUIT Command
    sprintf(buf, "QUIT\r\n");
    send(sock, buf, strlen(buf), 0);
    recv(sock, buf, BUFSIZE, 0);
    printf("%s", buf);
    
    //Close the Socket
    close(sock);
    
    return 0;
}