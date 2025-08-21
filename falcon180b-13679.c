//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 64
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} subscriber;

subscriber subscribers[MAX_EMAILS];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    if (num_subscribers >= MAX_EMAILS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }
    
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(subscriber) * (num_subscribers - i - 1));
            num_subscribers--;
            break;
        }
    }
}

void print_subscribers() {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    FILE* input_file = fopen("subscribers.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open subscribers.txt for reading.\n");
        return 1;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* name = strtok(line, " ");
        char* email = strtok(NULL, " ");
        
        if (name == NULL || email == NULL) {
            printf("Error: Invalid line in subscribers.txt: %s\n", line);
            continue;
        }
        
        add_subscriber(name, email);
    }
    
    fclose(input_file);
    
    printf("Current subscribers:\n");
    print_subscribers();
    
    FILE* output_file = fopen("subscribers.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open subscribers.txt for writing.\n");
        return 1;
    }
    
    fprintf(output_file, "Name <Email>\n");
    
    int i;
    for (i = 0; i < num_subscribers; i++) {
        fprintf(output_file, "%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
    
    fclose(output_file);
    
    return 0;
}