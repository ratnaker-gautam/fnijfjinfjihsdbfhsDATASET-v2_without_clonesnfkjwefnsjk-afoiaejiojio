//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void decrypt_notes(char *encrypted_notes, char *decryption_key) {
    int i, j;
    char decrypted_notes[MAX_BUFFER_SIZE];
    for (i = 0; encrypted_notes[i] != '\0'; i++) {
        for (j = 0; decryption_key[j] != '\0'; j++) {
            if (encrypted_notes[i] == decryption_key[j]) {
                decrypted_notes[i] = i + 65;
                break;
            }
        }
        if (decryption_key[j] == '\0') {
            decrypted_notes[i] = encrypted_notes[i];
        }
    }
    decrypted_notes[i] = '\0';
    printf("Decrypted content: %s\n", decrypted_notes);
}

int main() {
    FILE *fp_lost_notes, *fp_book;
    char encrypted_notes[MAX_BUFFER_SIZE];
    char decryption_key[MAX_BUFFER_SIZE];

    fp_lost_notes = fopen("lost_notes.txt", "r");
    if (fp_lost_notes == NULL) {
        printf("Error: Unable to open lost_notes.txt.\n");
        return 1;
    }

    fp_book = fopen("book.txt", "r");
    if (fp_book == NULL) {
        printf("Error: Unable to open book.txt.\n");
        fclose(fp_lost_notes);
        return 1;
    }

    fgets(encrypted_notes, MAX_BUFFER_SIZE, fp_lost_notes);
    fgets(decryption_key, MAX_BUFFER_SIZE, fp_book);

    decrypt_notes(encrypted_notes, decryption_key);

    fclose(fp_lost_notes);
    fclose(fp_book);

    return 0;
}