//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char sender[30];
    char receiver[30];
    char date[11];
    char message[201];
} LoveLetter;

void write_love_letter(const char *filename, const LoveLetter *letter) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    fprintf(fp, "%s %s %s %s\n", letter->sender, letter->receiver, letter->date, letter->message);
    fclose(fp);
}

void read_love_letter(const char *filename, LoveLetter *letter) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file for reading.\n");
        return;
    }

    fscanf(fp, "%s %s %s %s", letter->sender, letter->receiver, letter->date, letter->message);
    fclose(fp);
}

int main() {
    LoveLetter my_letter;
    strcpy(my_letter.sender, "John Doe");
    strcpy(my_letter.receiver, "Jane Doe");
    strcpy(my_letter.date, "14-02-2023");
    strcpy(my_letter.message, "My dearest Jane, your eyes are like the stars in the night sky. I love you more than words can express.");

    write_love_letter("love_letters.txt", &my_letter);

    LoveLetter read_letter;
    read_love_letter("love_letters.txt", &read_letter);

    printf("Sender: %s\n", read_letter.sender);
    printf("Receiver: %s\n", read_letter.receiver);
    printf("Date: %s\n", read_letter.date);
    printf("Message: %s\n", read_letter.message);

    return 0;
}