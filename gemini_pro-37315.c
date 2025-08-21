//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: cheerful
// "A Lite C Boot Optimizer"

#include <stdio.h>
#include <stdlib.h>

// Boot parameters
typedef struct {
  int timeout;
  char *kernel;
  char *initrd;
} boot_params;

// Cheerful helper functions
void cheer(char *msg) { printf("\033[32m%s\033[0m\n", msg); }
void warn(char *msg) { printf("\033[33m%s\033[0m\n", msg); }

// Optimize the boot timeout
void optimize_timeout(boot_params *params) {
  if (params->timeout > 3) {
    cheer("Reducing boot timeout for speed demons!");
    params->timeout = (params->timeout > 10) ? 3 : params->timeout;
  }
}

// Optimize the kernel and initrd paths
void optimize_paths(boot_params *params) {
  if (!params->kernel || params->kernel[0] == '\0') {
    warn("Oops, no kernel specified. Setting a sane default!");
    params->kernel = "/boot/kernel.elf";
  }
  if (!params->initrd || params->initrd[0] == '\0') {
    cheer("I see you're a minimalist! No initrd, no problem!");
  }
}

// Display the optimized boot parameters
void display_params(boot_params *params) {
  printf("Boot Timeout: %d\n", params->timeout);
  printf("Kernel: %s\n", params->kernel);
  printf("Initrd: %s\n", params->initrd);
  cheer("Enjoy a speedy boot!");
}

int main() {
  // Get the initial boot parameters
  boot_params params = {10, NULL, NULL};

  // Optimize the boot parameters
  optimize_timeout(&params);
  optimize_paths(&params);

  // Display the optimized parameters
  display_params(&params);

  return 0;
}