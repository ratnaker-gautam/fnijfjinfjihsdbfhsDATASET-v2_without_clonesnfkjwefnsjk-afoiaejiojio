//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char *title;
    char *content;
    time_t timestamp;
} diary_entry;

diary_entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *title, char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }
    
    diary[num_entries].title = strdup(title);
    diary[num_entries].content = strdup(content);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
    
    printf("Entry added successfully!\n");
}

void list_entries() {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }
    
    for (int i = 0; i < num_entries; i++) {
        printf("%d. %s\n", i + 1, diary[i].title);
    }
}

void view_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index!\n");
        return;
    }
    
    printf("Title: %s\n", diary[index].title);
    printf("Content: %s\n", diary[index].content);
    printf("Timestamp: %s\n", ctime(&diary[index].timestamp));
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index!\n");
        return;
    }
    
    free(diary[index].title);
    free(diary[index].content);
    
    for (int i = index + 1; i < num_entries; i++) {
        diary[i - 1] = diary[i];
    }
    
    num_entries--;
    
    printf("Entry deleted successfully!\n");
}

int main() {
    int choice;
    char title[100];
    char content[1000];
    int index;
    
    while (1) {
        printf("\nDigital Diary Menu\n");
        printf("1. Add Entry\n");
        printf("2. List Entries\n");
        printf("3. View Entry\n");
        printf("4. Delete Entry\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter title: ");
                scanf(" %[^\n]", title);
                printf("Enter content: ");
                scanf(" %[^\n]", content);
                add_entry(title, content);
                break;
            
            case 2:
                list_entries();
                break;
            
            case 3:
                printf("Enter entry index: ");
                scanf("%d", &index);
                view_entry(index - 1);
                break;
            
            case 4:
                printf("Enter entry index: ");
                scanf("%d", &index);
                delete_entry(index - 1);
                break;
            
            case 5:
                printf("Exiting...\n");
                return 0;
            
            default:
                printf("Invalid choice!\n");
                break;
        }
    }
    
    return 0;
}