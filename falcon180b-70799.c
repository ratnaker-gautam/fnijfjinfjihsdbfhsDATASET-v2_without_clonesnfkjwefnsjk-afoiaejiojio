//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: unmistakable
#include<stdio.h>
#include<string.h>

//Defining structure for phonebook entry
struct phonebook{
    char name[50];
    int phone;
};

//Function to add a new entry to the phonebook
void add_entry(struct phonebook *phonebook, int size, char *name, int phone){
    int i;
    for(i=0;i<size;i++){
        if(strcmp(phonebook[i].name,"")==0){
            strcpy(phonebook[i].name,name);
            phonebook[i].phone=phone;
            printf("\n%s added to phonebook!",name);
            return;
        }
    }
    printf("\nPhonebook is full!");
}

//Function to search for a specific entry in the phonebook
void search_entry(struct phonebook *phonebook, int size, char *name){
    int i;
    for(i=0;i<size;i++){
        if(strcmp(phonebook[i].name,name)==0){
            printf("\n%s's phone number is %d",name,phonebook[i].phone);
            return;
        }
    }
    printf("\nEntry not found!");
}

//Function to display all entries in the phonebook
void display_entries(struct phonebook *phonebook, int size){
    int i;
    for(i=0;i<size;i++){
        if(strcmp(phonebook[i].name,"")!=0){
            printf("\n%s's phone number is %d",phonebook[i].name,phonebook[i].phone);
        }
    }
}

//Main function
int main(){
    struct phonebook phonebook[10];
    int size=0,choice,i;

    //Initializing phonebook with empty entries
    for(i=0;i<10;i++){
        strcpy(phonebook[i].name,"");
    }

    //Loop for adding, searching and displaying entries
    while(1){
        printf("\nPhonebook Menu:\n");
        printf("1. Add entry\n2. Search entry\n3. Display all entries\n4. Exit");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                printf("\nEnter name: ");
                scanf("%s",&phonebook[size].name);
                printf("\nEnter phone number: ");
                scanf("%d",&phonebook[size].phone);
                add_entry(phonebook,10,phonebook[size].name,phonebook[size].phone);
                size++;
                break;

            case 2:
                printf("\nEnter name to search: ");
                scanf("%s",&phonebook[0].name);
                search_entry(phonebook,10,phonebook[0].name);
                break;

            case 3:
                display_entries(phonebook,10);
                break;

            case 4:
                printf("\nExiting program...");
                return 0;

            default:
                printf("\nInvalid choice!");
        }
    }

    return 0;
}