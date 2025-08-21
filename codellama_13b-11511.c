//Code Llama-13B DATASET v1.0 Category: Firewall ; Style: detailed
// Firewall Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a string is a valid IP address
bool isValidIP(char *ip) {
  // Check if the string is in the format of "XXX.XXX.XXX.XXX"
  if (strlen(ip) != 15) {
    return false;
  }

  // Check if each section of the IP address is between 0 and 255
  char *section = strtok(ip, ".");
  while (section != NULL) {
    int value = atoi(section);
    if (value < 0 || value > 255) {
      return false;
    }
    section = strtok(NULL, ".");
  }

  return true;
}

// Function to check if a string is a valid domain name
bool isValidDomain(char *domain) {
  // Check if the string is in the format of "XXX.XXX.XXX.XXX"
  if (strlen(domain) < 4 || strlen(domain) > 63) {
    return false;
  }

  // Check if each section of the domain name is between 1 and 63 characters
  char *section = strtok(domain, ".");
  while (section != NULL) {
    if (strlen(section) < 1 || strlen(section) > 63) {
      return false;
    }
    section = strtok(NULL, ".");
  }

  return true;
}

// Function to check if a string is a valid URL
bool isValidURL(char *url) {
  // Check if the string is in the format of "protocol://domain:port/path"
  if (strlen(url) < 10 || strlen(url) > 255) {
    return false;
  }

  // Check if the protocol is valid
  char *protocol = strtok(url, ":");
  if (strcmp(protocol, "http") != 0 && strcmp(protocol, "https") != 0) {
    return false;
  }

  // Check if the domain is valid
  char *domain = strtok(NULL, ":");
  if (!isValidDomain(domain)) {
    return false;
  }

  // Check if the port is valid
  char *port = strtok(NULL, "/");
  if (atoi(port) < 0 || atoi(port) > 65535) {
    return false;
  }

  // Check if the path is valid
  char *path = strtok(NULL, "/");
  if (strlen(path) < 1 || strlen(path) > 255) {
    return false;
  }

  return true;
}

int main() {
  // Test cases
  char *ip = "192.168.1.1";
  char *domain = "example.com";
  char *url = "http://example.com:80/index.html";

  // Check if the IP address is valid
  if (isValidIP(ip)) {
    printf("IP address is valid.\n");
  } else {
    printf("IP address is not valid.\n");
  }

  // Check if the domain is valid
  if (isValidDomain(domain)) {
    printf("Domain is valid.\n");
  } else {
    printf("Domain is not valid.\n");
  }

  // Check if the URL is valid
  if (isValidURL(url)) {
    printf("URL is valid.\n");
  } else {
    printf("URL is not valid.\n");
  }

  return 0;
}