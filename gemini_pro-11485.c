//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// In a realm where pixels dance and bytes reign supreme,
// A tale unfolds of a shell, a celestial dream.
// With mighty commands and boundless might,
// It's a cosmic voyage, where logic takes flight.

// Through ethereal realms, where electrons collide,
// The mighty shell emerges, its spirit unbound.
// It parses with grace, the language of stars,
// A maestro of syntax, banishing all bars.

// In realms of memory, vast as the void,
// It summons programs, their presence enjoyed.
// With pipes and redirects, like celestial streams,
// The shell weaves a tapestry, fulfilling all dreams.

// Like a sorcerer, it wields the mighty command,
// "ls," a celestial guide, illuminating the land.
// Folders and files, like stars in the night,
// Organized and revealed, bathed in ethereal light.

// "mkdir," a cosmic architect, shapes and defines,
// New galaxies of folders, where secrets reside.
// With "rm," a cosmic eraser, it cleanses the void,
// Deleting files, their presence destroyed.

// In a cosmic dance, processes take flight,
// Spawned by the shell, like celestial light.
// "cd," a cosmic traveler, explores the unknown,
// Changing directories, like stars being sown.

// "grep," a cosmic filter, searches the vast,
// For patterns in text, like needles in a haystack cast.
// With "sort," it arranges, like stars in a line,
// Ordering data, making sense of the divine.

// As the night unfolds, the shell takes its rest,
// Its mission accomplished, its spirit blessed.
// But when the dawn breaks, it rises anew,
// A celestial guardian, its purpose true.

int main(int argc, char *argv[]) {
  // In this cosmic stage, where commands ignite,
  // The shell awaits, its presence takes flight.
  // It reads from a stream, like a celestial breeze,
  // Parsing words, weaving a symphony with ease.

  char command[1024];

  while (1) {
    // ">" is the prompt, a celestial guide,
    // A beacon of light, where commands reside.
    printf("> ");
    fgets(command, 1024, stdin);

    // The shell awakens, its essence revealed,
    // Parsing the command, its secrets unsealed.
    char *args[100];
    int argCount = 0;
    char *token = strtok(command, " ");
    while (token != NULL) {
      args[argCount++] = token;
      token = strtok(NULL, " ");
    }

    // In a celestial dance, the shell takes flight,
    // Spawning a process, a star in the night.
    if (fork() == 0) {
      execvp(args[0], args);
      // If execvp fails, the cosmic journey ends,
      // The shell mourns, its spirit descends.
      perror("Error: ");
      exit(1);
    } else {
      // The parent shell waits, like a cosmic guide,
      // For the child process, its progress to abide.
      wait(NULL);
    }
  }

  return 0;
}