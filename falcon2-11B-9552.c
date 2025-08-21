//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check if a string contains a specific keyword
bool checkKeyword(char* email, char* keyword) {
    char* words[10];
    words[0] = "credit";
    words[1] = "card";
    words[2] = "viagra";
    words[3] = "loan";
    words[4] = "discount";
    words[5] = "free";
    words[6] = "offer";
    words[7] = "money";
    words[8] = "winner";
    words[9] = "prize";

    for(int i=0; i<10; i++) {
        if(strstr(email, words[i])) {
            return true;
        }
    }

    return false;
}

// Function to process a file and mark emails as spam or not
void processFile(char* fileName) {
    FILE* fp = fopen(fileName, "r");
    if(fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    char line[1000];
    while(fgets(line, sizeof(line), fp)) {
        if(line[0] == '>') {
            char* email = strtok(line, " \t\n");
            if(checkKeyword(email, "credit") || checkKeyword(email, "card") || checkKeyword(email, "viagra") || checkKeyword(email, "loan") || checkKeyword(email, "discount") || checkKeyword(email, "free") || checkKeyword(email, "offer") || checkKeyword(email, "money") || checkKeyword(email, "winner") || checkKeyword(email, "prize")) {
                printf("Spam email detected: %s\n", email);
            } else {
                printf("Not spam email: %s\n", email);
            }
        }
    }

    fclose(fp);
}

int main() {
    processFile("emails.txt");
    return 0;
}