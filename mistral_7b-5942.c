//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LENGTH 100
#define FILE_NAME "love_letters.txt"

void write_love_letter(const char *name) {
    char love_message[MAX_LENGTH];
    FILE *file = fopen(FILE_NAME, "a");

    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", FILE_NAME);
        return;
    }

    printf("Dear %s,\n", name);
    sprintf(love_message, "\nYour eyes are like the stars in the night sky,\n");
    fputs(love_message, file);

    sprintf(love_message, "Your smile brightens my day,\n");
    fputs(love_message, file);

    sprintf(love_message, "I love the way your laughter sounds,\n");
    fputs(love_message, file);

    sprintf(love_message, "My heart beats faster when you're near,\n");
    fputs(love_message, file);

    sprintf(love_message, "Your touch sets my soul on fire,\n");
    fputs(love_message, file);

    sprintf(love_message, "I long for the moments we share,\n");
    fputs(love_message, file);

    sprintf(love_message, "I am yours forever and always,\n");
    fputs(love_message, file);

    sprintf(love_message, "Yours truly,\n");
    fputs(love_message, file);

    fclose(file);

    printf("Your love letter has been written.\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <name>\n", argv[0]);
        return 1;
    }

    write_love_letter(argv[1]);

    return 0;
}