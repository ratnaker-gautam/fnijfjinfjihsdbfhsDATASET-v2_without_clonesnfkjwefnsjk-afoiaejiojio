//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A simple file system simulation in a distributed style.

// The file system is represented by a collection of files, each of which is
// identified by a unique name. Each file has a size, which is measured in
// bytes, and a content, which is a sequence of bytes.

// The file system is accessed through a set of commands, which are sent to a
// file server. The file server is responsible for managing the file system and
// executing the commands.

// The commands are as follows:

// - create <file name> <file size>: Creates a new file with the given name and
//   size.
// - read <file name> <offset> <length>: Reads the specified number of bytes
//   from the file at the given offset.
// - write <file name> <offset> <data>: Writes the specified data to the file at
//   the given offset.
// - delete <file name>: Deletes the specified file.

// The file server listens for commands on a specific port. When a command is
// received, the file server executes the command and sends a response back to
// the client.

// The following code shows a simple implementation of a file server.

// The file server listens for commands on port 8080.
int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = 8080;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    bzero(buffer, 256);
    read(newsockfd, buffer, 255);

    // Parse the command.
    char *command = strtok(buffer, " ");
    char *file_name = strtok(NULL, " ");
    char *offset_str = strtok(NULL, " ");
    char *length_str = strtok(NULL, " ");
    char *data = strtok(NULL, "\n");

    // Execute the command.
    int offset = atoi(offset_str);
    int length = atoi(length_str);

    if (strcmp(command, "create") == 0) {
      // Create a new file.
      int file_size = atoi(file_name);
      FILE *file = fopen(file_name, "w");
      if (file == NULL) {
        perror("ERROR creating file");
        exit(1);
      }
      fclose(file);

      // Send a response back to the client.
      char response[256];
      sprintf(response, "File created successfully.\n");
      write(newsockfd, response, strlen(response));
    } else if (strcmp(command, "read") == 0) {
      // Read from a file.
      FILE *file = fopen(file_name, "r");
      if (file == NULL) {
        perror("ERROR opening file");
        exit(1);
      }

      fseek(file, offset, SEEK_SET);
      char content[length];
      fread(content, 1, length, file);
      fclose(file);

      // Send the content back to the client.
      write(newsockfd, content, length);
    } else if (strcmp(command, "write") == 0) {
      // Write to a file.
      FILE *file = fopen(file_name, "r+");
      if (file == NULL) {
        perror("ERROR opening file");
        exit(1);
      }

      fseek(file, offset, SEEK_SET);
      fwrite(data, 1, length, file);
      fclose(file);

      // Send a response back to the client.
      char response[256];
      sprintf(response, "Data written successfully.\n");
      write(newsockfd, response, strlen(response));
    } else if (strcmp(command, "delete") == 0) {
      // Delete a file.
      if (remove(file_name) == 0) {
        // Send a response back to the client.
        char response[256];
        sprintf(response, "File deleted successfully.\n");
        write(newsockfd, response, strlen(response));
      } else {
        // Send an error message back to the client.
        char response[256];
        sprintf(response, "Error deleting file.\n");
        write(newsockfd, response, strlen(response));
      }
    } else {
      // Send an error message back to the client.
      char response[256];
      sprintf(response, "Invalid command.\n");
      write(newsockfd, response, strlen(response));
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}