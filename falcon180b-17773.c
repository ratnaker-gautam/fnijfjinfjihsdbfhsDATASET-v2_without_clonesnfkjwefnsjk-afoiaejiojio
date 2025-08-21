//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: paranoid
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_CONTACTS 1000
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20

typedef struct{
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
    int num_digits;
} Contact;

int main(){
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;
    char input_buffer[1000];
    int input_index = 0;
    while(1){
        printf("\nEnter a contact name and number (or type 'quit' to exit):\n");
        fgets(input_buffer, 1000, stdin);
        if(strcmp(input_buffer, "quit") == 0){
            break;
        }
        input_buffer[strcspn(input_buffer, "\n")] = '\0';
        char *name_ptr = strtok(input_buffer, " ");
        char *number_ptr = strtok(NULL, " ");
        if(name_ptr == NULL || number_ptr == NULL){
            printf("Invalid input. Please try again.\n");
            continue;
        }
        int name_len = strlen(name_ptr);
        if(name_len > MAX_NAME_LEN){
            printf("Name is too long. Please try again.\n");
            continue;
        }
        int number_len = strlen(number_ptr);
        if(number_len > MAX_NUMBER_LEN){
            printf("Number is too long. Please try again.\n");
            continue;
        }
        for(int i = 0; i < name_len; i++){
            if(!isalpha(name_ptr[i])){
                printf("Name contains invalid characters. Please try again.\n");
                continue;
            }
        }
        for(int i = 0; i < number_len; i++){
            if(!isdigit(number_ptr[i])){
                printf("Number contains invalid characters. Please try again.\n");
                continue;
            }
        }
        for(int i = 0; i < num_contacts; i++){
            if(strcmp(contacts[i].name, name_ptr) == 0){
                printf("Contact already exists. Please try again.\n");
                continue;
            }
        }
        strcpy(contacts[num_contacts].name, name_ptr);
        strcpy(contacts[num_contacts].number, number_ptr);
        contacts[num_contacts].num_digits = number_len;
        num_contacts++;
        printf("Contact added successfully.\n");
    }
    return 0;
}