//Gemma-7B DATASET v1.0 Category: Antivirus scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Virus {
    char name[50];
    char signature[1024];
    int severity;
} Virus;

Virus viruses[] = {
    {"Conficker", "A worm that exploits vulnerabilities in Microsoft Windows systems.", 3},
    {"Stuxnet", "A worm used in the Stuxnet attacks against Iran.", 3},
    {"Mirai", "A botnet worm that targets IoT devices.", 2},
    {"WannaCry", "A ransomware worm that encrypts victim files.", 3}
};

int scan(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char buffer[1024];
    int i = 0;
    while (fgets(buffer, 1024, fp) != NULL) {
        for (int j = 0; j < 4; j++) {
            if (strstr(buffer, viruses[j].signature)) {
                fclose(fp);
                return -2;
            }
        }
        i++;
    }

    fclose(fp);
    return 0;
}

int main() {
    char filename[] = "sample.txt";
    int result = scan(filename);

    if (result == -1) {
        printf("Error opening file.\n");
    } else if (result == -2) {
        printf("Virus found.\n");
    } else {
        printf("No viruses found.\n");
    }

    return 0;
}