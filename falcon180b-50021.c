//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct entry{
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
}Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content){
    if(num_entries >= MAX_ENTRIES){
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void view_entries(){
    if(num_entries == 0){
        printf("No entries found.\n");
        return;
    }
    printf("Title\tTimestamp\n");
    for(int i=0; i<num_entries; i++){
        printf("%s\t%s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

void delete_entry(int index){
    if(index < 0 || index >= num_entries){
        printf("Error: Invalid entry index.\n");
        return;
    }
    for(int i=index; i<num_entries-1; i++){
        strcpy(entries[i].title, entries[i+1].title);
        strcpy(entries[i].content, entries[i+1].content);
        entries[i].timestamp = entries[i+1].timestamp;
    }
    num_entries--;
}

void search_entry(char* keyword){
    if(num_entries == 0){
        printf("No entries found.\n");
        return;
    }
    for(int i=0; i<num_entries; i++){
        if(strstr(entries[i].title, keyword) || strstr(entries[i].content, keyword)){
            printf("Title: %s\nContent:\n%s\n", entries[i].title, entries[i].content);
        }
    }
}

int main(){
    char choice;
    do{
        printf("Digital Diary\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Delete Entry\n");
        printf("4. Search Entry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch(choice){
            case '1':
                char title[MAX_ENTRY_LENGTH], content[MAX_ENTRY_LENGTH];
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%[^\n]", content);
                add_entry(title, content);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                int index;
                printf("Enter entry index to delete: ");
                scanf("%d", &index);
                delete_entry(index);
                break;
            case '4':
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entry(keyword);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }while(choice!= '5');
    return 0;
}