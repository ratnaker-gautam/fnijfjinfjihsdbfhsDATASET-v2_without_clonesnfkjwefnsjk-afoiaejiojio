//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: multiplayer
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<time.h>

#define MAX_VIRUSES 20
#define MAX_FILE_NAME 100
#define MAX_FILE_DATA 10000

typedef struct virus {
    char name[MAX_FILE_NAME];
    char signature[MAX_FILE_DATA];
} virus;

virus viruses[MAX_VIRUSES] = {
    {"Trojan", "Trojan.exe"},
    {"Virus", "Virus.exe"},
    {"Worm", "Worm.exe"}
};

int num_viruses = sizeof(viruses)/sizeof(virus);

int is_infected(char* file_data, virus* virus) {
    int i;
    for(i=0; i<strlen(file_data) && i<strlen(virus->signature); i++) {
        if(tolower(file_data[i])!= tolower(virus->signature[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int num_files;
    char file_name[MAX_FILE_NAME];
    char file_data[MAX_FILE_DATA];
    int i;
    time_t current_time;
    srand(time(&current_time));
    printf("Welcome to the C Antivirus Scanner!\n");
    printf("Scanning for %d viruses...\n", num_viruses);
    for(i=0; i<num_viruses; i++) {
        printf("Scanning for %s...\n", viruses[i].name);
        if(is_infected(file_data, &viruses[i])) {
            printf("Virus found in %s!\n", file_name);
        }
    }
    return 0;
}