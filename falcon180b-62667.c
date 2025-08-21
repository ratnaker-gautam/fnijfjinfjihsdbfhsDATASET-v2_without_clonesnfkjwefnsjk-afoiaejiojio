//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1000
#define PASSWORD "password"

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LEN];
} Entry;

void init(void) {
    system("mkdir diary");
    FILE *file = fopen("diary/entries.txt", "w");
    if (file == NULL) {
        printf("Error creating entries file.\n");
        exit(1);
    }
    fprintf(file, "Date\tEntry\n");
    fclose(file);
}

void add_entry(char *date, char *entry) {
    char path[50];
    strcpy(path, "diary/entries.txt");
    FILE *file = fopen(path, "a");
    if (file == NULL) {
        printf("Error opening entries file.\n");
        exit(1);
    }
    fprintf(file, "%s\t%s\n", date, entry);
    fclose(file);
}

void list_entries(void) {
    char path[50];
    strcpy(path, "diary/entries.txt");
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Error opening entries file.\n");
        exit(1);
    }
    while (fgets(path, sizeof(path), file)!= NULL) {
        printf("%s", path);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    char date[20];
    time_t now = time(NULL);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    char password[20];
    printf("Enter password: ");
    scanf("%s", password);

    if (strcmp(password, PASSWORD)!= 0) {
        printf("Incorrect password.\n");
        return 1;
    }

    int choice;
    while (1) {
        printf("\n1. Add entry\n2. List entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char entry[MAX_ENTRY_LEN];
            printf("Enter entry: ");
            fgets(entry, sizeof(entry), stdin);
            entry[strcspn(entry, "\n")] = '\0'; // remove newline character
            add_entry(date, entry);
            break;

        case 2:
            list_entries();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}