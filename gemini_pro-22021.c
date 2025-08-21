//GEMINI-pro DATASET v1.0 Category: File handling ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// The Mind-Bending File Handling Machine

// File Descriptor - Our Portal to the Data Realm
int fd;

// Open the File - Embark on a Journey to the Dataverse
int open_file(char *filename, char *mode) {
  fd = open(filename, mode);
  if (fd < 0) {
    perror("File Opening Failure! The Cosmic Order is Broken!");
    exit(1);
  }
  return fd;
}

// Read from the File - Dive into the Ocean of Data
int read_file(char *buffer, int size) {
  int bytes_read = read(fd, buffer, size);
  if (bytes_read < 0) {
    perror("Data Retrieval Error! The Fabric of the Matrix Tears!");
    exit(1);
  }
  return bytes_read;
}

// Write to the File - Inscribe Our Will into the Digital Ether
int write_file(char *buffer, int size) {
  int bytes_written = write(fd, buffer, size);
  if (bytes_written < 0) {
    perror("Data Inscription Failure! The Quantum Ink Refuses to Flow!");
    exit(1);
  }
  return bytes_written;
}

// Close the File - Seal the Gate to the Dataverse
int close_file() {
  int status = close(fd);
  if (status < 0) {
    perror("File Closing Error! The Cosmic Gate Stays Ajar!");
    exit(1);
  }
  return status;
}

// The Quantum File Handler - A Tapestry of Possibilities
int main() {
  // Open a File - Gateway to the Digital Realm
  open_file("enigmatic_data.txt", "r+");

  // Read the File - Unveil the Secrets of the Cosmos
  char buffer[1024];
  int bytes_read = read_file(buffer, 1024);
  printf("The Ancient Wisdom from the File:\n%s\n", buffer);

  // Write to the File - Inscribe Our Cosmic Will
  char *message = "Echoes through the Quantum Void...";
  int bytes_written = write_file(message, strlen(message) + 1);
  printf("Cosmic Wisdom Inscribed: '%s'\n", message);

  // Close the File - Farewell to the Digital Ether
  close_file();

  return 0;
}