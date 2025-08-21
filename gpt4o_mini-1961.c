//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_ENTRIES 50
#define MAX_LENGTH 100

typedef struct {
    char website[MAX_LENGTH];
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
} Entry;

Entry passwordList[MAX_ENTRIES];
int entryCount = 0;

void delay(int seconds) {
    sleep(seconds);
}

void printRomanticLine(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", text[i]);
        fflush(stdout);
        delay(1);
    }
    printf("\n");
}

void welcome() {
    printRomanticLine("Welcome to the Secret Garden of Passwords,");
    printRomanticLine("Where each hidden treasure awaits to be discovered.");
    printRomanticLine("Let us safeguard your secrets with the utmost care...");
}

void addEntry() {
    if(entryCount >= MAX_ENTRIES) {
        printRomanticLine("Oh dear, the garden is full of secrets!");
        return;
    }
    
    printRomanticLine("Enter the website you wish to entrust:");
    scanf("%s", passwordList[entryCount].website);
    
    printRomanticLine("Now, whisper your username:");
    scanf("%s", passwordList[entryCount].username);
    
    printRomanticLine("And the sacred password you wish to protect:");
    scanf("%s", passwordList[entryCount].password);
    
    entryCount++;
    printRomanticLine("Your secrets have been safely tucked away in the garden...");
}

void viewEntries() {
    if(entryCount == 0) {
        printRomanticLine("The garden is void of treasures, only whispers remain...");
        return;
    }

    printRomanticLine("Behold, the secrets of your heart:");
    for(int i = 0; i < entryCount; i++) {
        printf("Website: %s, Username: %s, Password: %s\n", 
                passwordList[i].website, 
                passwordList[i].username, 
                passwordList[i].password);
    }
}

void deleteEntry() {
    if(entryCount == 0) {
        printRomanticLine("What a somber tale! No secrets to serenade...");
        return;
    }

    printRomanticLine("Which secret shall we release back into the ether? (0 to exit)");
    for(int i = 0; i < entryCount; i++) {
        printf("%d. %s\n", i + 1, passwordList[i].website);
    }

    int index;
    scanf("%d", &index);
    
    if(index < 1 || index > entryCount) {
        printRomanticLine("Alas! You chose an incorrect secret...");
        return;
    }

    for(int i = index - 1; i < entryCount - 1; i++) {
        passwordList[i] = passwordList[i + 1];
    }

    entryCount--;
    printRomanticLine("The chosen secret has returned to the shadows...");
}

void exitProgram() {
    printRomanticLine("As the sun sets upon our garden,");
    printRomanticLine("May your secrets bloom forever in your heart.");
    exit(0);
}

int main() {
    int choice;
    
    welcome();

    while(1) {
        printf("\nChoose your magic (1-Add, 2-View, 3-Delete, 4-Exit): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addEntry();
                break;
            case 2:
                viewEntries();
                break;
            case 3:
                deleteEntry();
                break;
            case 4:
                exitProgram();
                break;
            default:
                printRomanticLine("A mysterious choice! Choose wisely, dear heart...");
        }
    }

    return 0;
}