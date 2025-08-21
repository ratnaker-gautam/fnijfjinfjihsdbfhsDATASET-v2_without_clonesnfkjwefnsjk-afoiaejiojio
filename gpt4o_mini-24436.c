//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO_NAME "magic_potion_fifo"
#define MAX_BUF 80

void witch() {
    char potion[MAX_BUF];
    // Crafting a potion
    for (int i = 0; i < 5; i++) {
        sprintf(potion, "Potion #%d: Elixir of Eternal Youth", i + 1);
        printf("🧙‍♀️ Witch: Crafting %s...\n", potion);
        sleep(2);  // Simulating potion crafting time

        // Write potion to the pipe
        FILE *fifo = fopen(FIFO_NAME, "w");
        if (fifo == NULL) {
            perror("Witch: Failed to open FIFO");
            exit(EXIT_FAILURE);
        }
        
        fprintf(fifo, "%s\n", potion);
        fclose(fifo);
        printf("🧙‍♀️ Witch: %s is ready to be tested!\n", potion);
        sleep(1); // Time before crafting next potion
    }
}

void wizard() {
    char potion[MAX_BUF];
    // Testing potions
    while (1) {
        // Open the pipe for reading
        FILE *fifo = fopen(FIFO_NAME, "r");
        if (fifo == NULL) {
            perror("Wizard: Failed to open FIFO");
            exit(EXIT_FAILURE);
        }

        // Read potion
        if (fgets(potion, sizeof(potion), fifo) != NULL) {
            printf("🧙 Wizard: Testing %s...\n", potion);
            sleep(3);  // Simulating potion testing time
            printf("🧙 Wizard: The %s is a success!\n", potion);
        } else {
            break; // End of file
        }
        
        fclose(fifo);
    }
}

int main() {
    // Create the named pipe (FIFO)
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Could not create FIFO");
        exit(EXIT_FAILURE);
    }
    
    // Fork into two processes: witch and wizard
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process: Wizard
        wizard();
    } else {
        // Parent process: Witch
        witch();
    }

    // Cleanup
    unlink(FIFO_NAME);
    printf("🔚 Magical interactions concluded! 🎉\n");

    return 0;
}