//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: future-proof
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

//Function to check if input is valid
int is_valid_input(char *input){
    int len = strlen(input);
    if(len <= 0 || len >= 100){
        return 0;
    }
    for(int i = 0; i < len; i++){
        if(!isalpha(input[i])){
            return 0;
        }
    }
    return 1;
}

//Function to print a message
void print_message(char *message){
    printf("%s", message);
}

//Function to print the current room
void print_room(int room){
    switch(room){
        case 1:
            printf("You are in a dark, damp dungeon. The walls are covered in moss and there is a faint smell of decay in the air. There is a door to the east.\n");
            break;
        case 2:
            printf("You find yourself in a brightly lit room with white walls and a polished marble floor. There is a door to the west.\n");
            break;
        case 3:
            printf("You enter a large chamber with high ceilings and ornate decorations. There is a throne at the far end of the room. A door leads out to the east.\n");
            break;
        default:
            printf("Invalid room number.\n");
            break;
    }
}

//Function to move between rooms
void move_to_room(int *current_room, int direction){
    switch(direction){
        case 1:
            (*current_room)++;
            break;
        case 2:
            (*current_room)--;
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

//Function to handle user input
void handle_input(char *input, int *current_room){
    if(is_valid_input(input)){
        if(strcmp(input, "go east") == 0){
            move_to_room(current_room, 1);
        }
        else if(strcmp(input, "go west") == 0){
            move_to_room(current_room, 2);
        }
        else{
            printf("I'm sorry, I didn't understand your command.\n");
        }
    }
    else{
        printf("Invalid input. Please enter a valid command.\n");
    }
}

int main(){
    int current_room = 1;
    char input[100];

    while(1){
        print_room(current_room);
        printf("> ");
        fgets(input, sizeof(input), stdin);
        handle_input(input, &current_room);
    }

    return 0;
}