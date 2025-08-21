//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: creative
// The Enchanted Proxy: A Tale of Bits and Bytes

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <string.h>

// The Enchanted Realm of the Web Server
#define SERVER_PORT 8080
char *SERVER_IP = "www.example.com";

// The Proxy's Crystal Ball
#define PORT 8000
#define QUEUE_SIZE 10

// The Wise Apprentice: Logarithmic Whisperer
#define LOG_ERROR(...) fprintf(stderr, __VA_ARGS__)
#define LOG_INFO(...) fprintf(stdout, __VA_ARGS__)

// The Eternal Source of Wisdom: The Main Invocation
int main(int argc, char **argv) {

  // Forge the Proxy's Crystal Ball
  int proxySocket = socket(AF_INET, SOCK_STREAM, 0);
  if (proxySocket == -1) {
    LOG_ERROR("Failed to create the Proxy's Crystal Ball\n");
    return -1;
  }

  // Bind the Crystal Ball to the Enchanted Realm
  struct sockaddr_in proxyAddress;
  memset(&proxyAddress, 0, sizeof(proxyAddress));
  proxyAddress.sin_family = AF_INET;
  proxyAddress.sin_addr.s_addr = htonl(INADDR_ANY);
  proxyAddress.sin_port = htons(PORT);

  if (bind(proxySocket, (struct sockaddr*)&proxyAddress, sizeof(proxyAddress)) == -1) {
    LOG_ERROR("Failed to bind the Proxy's Crystal Ball\n");
    return -1;
  }

  // Become a Patient Listener
  if (listen(proxySocket, QUEUE_SIZE) == -1) {
    LOG_ERROR("Failed to listen for distant whispers\n");
    return -1;
  }

  // The Eternal Loop of Proxy Whispering
  while (1) {

    // Await a Seeker of Knowledge
    struct sockaddr_in clientAddress;
    socklen_t clientAddressSize = sizeof(clientAddress);
    int clientSocket = accept(proxySocket, (struct sockaddr*)&clientAddress, &clientAddressSize);
    if (clientSocket == -1) {
      LOG_ERROR("Failed to accept the seeker's request\n");
      continue;
    }

    // Receive the Seeker's Request
    char request[1024];
    int bytesReceived = recv(clientSocket, request, sizeof(request), 0);
    if (bytesReceived <= 0) {
      LOG_ERROR("Failed to receive the seeker's request\n");
      close(clientSocket);
      continue;
    }

    // Parse the Request: A Quest for the Wise Web Server
    char *webServerAddress = strstr(request, "Host: ");
    if (webServerAddress == NULL) {
      LOG_ERROR("Failed to find the web server's address in the request\n");
      close(clientSocket);
      continue;
    }
    webServerAddress += strlen("Host: ");
    char *webServerAddressEnd = strchr(webServerAddress, '\n');
    if (webServerAddressEnd == NULL) {
      LOG_ERROR("Failed to find the end of the web server's address in the request\n");
      close(clientSocket);
      continue;
    }
    *webServerAddressEnd = '\0';

    // Embark on the Quest: Connect to the Distant Realm
    struct sockaddr_in webServerAddressInfo;
    memset(&webServerAddressInfo, 0, sizeof(webServerAddressInfo));
    webServerAddressInfo.sin_family = AF_INET;
    webServerAddressInfo.sin_addr.s_addr = inet_addr(webServerAddress);
    webServerAddressInfo.sin_port = htons(SERVER_PORT);

    int webServerSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (webServerSocket == -1) {
      LOG_ERROR("Failed to create a socket to connect to the web server\n");
      close(clientSocket);
      continue;
    }

    if (connect(webServerSocket, (struct sockaddr*)&webServerAddressInfo, sizeof(webServerAddressInfo)) == -1) {
      LOG_ERROR("Failed to connect to the web server\n");
      close(clientSocket);
      close(webServerSocket);
      continue;
    }

    // Relay the Seeker's Request to the Web Server
    if (send(webServerSocket, request, bytesReceived, 0) == -1) {
      LOG_ERROR("Failed to send the seeker's request to the web server\n");
      close(clientSocket);
      close(webServerSocket);
      continue;
    }

    // Eavesdrop on the Web Server's Response
    char response[1024];
    int bytesSent = recv(webServerSocket, response, sizeof(response), 0);
    if (bytesSent <= 0) {
      LOG_ERROR("Failed to receive the web server's response\n");
      close(clientSocket);
      close(webServerSocket);
      continue;
    }

    // Unveil the Secrets of the Web Server to the Seeker
    if (send(clientSocket, response, bytesSent, 0) == -1) {
      LOG_ERROR("Failed to send the web server's response to the seeker\n");
      close(clientSocket);
      close(webServerSocket);
      continue;
    }

    // Close the Books of Knowledge
    close(clientSocket);
    close(webServerSocket);
  }

  // The Proxy's Eternal Vigil
  close(proxySocket);
  LOG_INFO("The Enchanted Proxy: A Guardian of the Internet\n");
  return 0;
}