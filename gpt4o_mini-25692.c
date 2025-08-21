//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // for usleep
#include <pthread.h> // for threading

typedef struct {
    char *character;
    char *lines;
} Dialogue;

void *speak(void *arg) {
    Dialogue *dialogue = (Dialogue *)arg;
    for (int i = 0; i < strlen(dialogue->lines); i++) {
        printf("%s: %c", dialogue->character, dialogue->lines[i]);
        fflush(stdout);
        usleep(100000); // Simulate pause for dramatic effect
    }
    printf("\n");
    return NULL;
}

int main() {
    pthread_t romeo_thread, juliet_thread;

    Dialogue romeo = {
        "Romeo",
        "But, soft! What light through yonder window breaks? 'Tis the east, and Juliet is the sun."
    };

    Dialogue juliet = {
        "Juliet",
        "O Romeo, Romeo! wherefore art thou Romeo? Deny thy father and refuse thy name;"
    };

    printf("A browser plugin dialogue scene:\n\n");

    // Creating threads for both characters
    pthread_create(&romeo_thread, NULL, speak, (void *)&romeo);
    pthread_create(&juliet_thread, NULL, speak, (void *)&juliet);

    // Wait for both threads to finish
    pthread_join(romeo_thread, NULL);
    pthread_join(juliet_thread, NULL);

    printf("\nThe tragic tale of Romeo and Juliet unfolds...\n");

    // Final closing statement
    printf("Thus, through a misunderstanding, their love became a tale of woe, forever etched in time...\n");

    // Plugin's humble end
    printf("A plugin built not only on code, but on the timeless echoes of love.\n");

    return 0;
}