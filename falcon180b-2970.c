//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_ENTRIES 1000

typedef struct {
    char date[10];
    char entry[1000];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    printf("Digital Diary\n");
    printf("--------------------\n");
    for(int i=0; i<num_entries; i++) {
        printf("%s\t%s\n", diary[i].date, diary[i].entry);
    }
}

void search_entries(char* keyword) {
    int count = 0;
    for(int i=0; i<num_entries; i++) {
        if(strstr(diary[i].entry, keyword)!= NULL) {
            printf("%s\t%s\n", diary[i].date, diary[i].entry);
            count++;
        }
    }
    if(count == 0) {
        printf("No entries found.\n");
    }
}

int main() {
    char choice;
    do {
        printf("\nDigital Diary\n");
        printf("--------------------\n");
        printf("1. Add Entry\n");
        printf("2. Print Entries\n");
        printf("3. Search Entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                char date[10], entry[1000];
                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                fgets(entry, sizeof(entry), stdin);
                entry[strcspn(entry, "\n")] = '\0'; // remove newline character
                add_entry(date, entry);
                break;
            case '2':
                print_entries();
                break;
            case '3':
                char keyword[100];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case '4':
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '4');
    return 0;
}