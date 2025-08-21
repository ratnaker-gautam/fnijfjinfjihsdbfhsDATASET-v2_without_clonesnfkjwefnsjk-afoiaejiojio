//MISTRAL-7B DATASET v1.0 Category: Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 5
#define BLOCK_SIZE 4

typedef struct {
    char name[32];
    char key[KEY_LENGTH];
} Person;

void encodeMessage(char* message, char key) {
    int i;
    for (i = 0; message[i] != '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (char)(((int)message[i] - 65 + key) % 26 + 65);
        }
    }
}

void findKey(Person suspects[], int numSuspects, char message[]) {
    int i, j, k;
    char suspectKey[KEY_LENGTH];
    char encodedMessage[strlen(message) + 1];

    for (i = 0; i < numSuspects; i++) {
        strcpy(encodedMessage, message);
        encodeMessage(encodedMessage, suspects[i].key[0]);
        for (j = 1; j < KEY_LENGTH; j++) {
            encodeMessage(encodedMessage, suspects[i].key[j]);
        }

        int flag = 1;
        for (k = 0; message[k] != '\0'; k++) {
            if (message[k] != encodedMessage[k]) {
                flag = 0;
                break;
            }
        }

        if (flag) {
            printf("Suspect %s has the correct key!\n", suspects[i].name);
            return;
        }
    }

    printf("No suspect found with the correct key.\n");
}

int main() {
    int numSuspects = 3;
    Person suspects[numSuspects];

    strcpy(suspects[0].name, "Moriarty");
    strcpy(suspects[0].key, "E");

    strcpy(suspects[1].name, "Watson");
    strcpy(suspects[1].key, "C");

    strcpy(suspects[2].name, "Holmes");
    strcpy(suspects[2].key, "S");

    char message[strlen("elementary my dear watson") + 1];
    strcpy(message, "elementary my dear watson");

    findKey(suspects, numSuspects, message);

    return 0;
}