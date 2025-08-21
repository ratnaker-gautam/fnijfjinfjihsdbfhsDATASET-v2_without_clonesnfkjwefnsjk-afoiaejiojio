//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, inventory[] = {0, 0, 0}, room = 1;

    system("CLS");

    switch (room)
    {
        case 1:
            printf("You find yourself in a dusty tavern. The smell of ale and smoke fills the air. Two patrons are seated at the bar, and a bartender stands behind it.\n");
            printf("What do you want to do? (1) Talk to the bartender, (2) Approach the patrons, (3) Inspect the tavern.\n");
            scanf("%d", &choice);

            switch (choice)
            {
                case 1:
                    printf("You approach the bartender and ask him about the tavern.\n");
                    printf("The bartender tells you that the tavern is a popular meeting place for travelers and locals.\n");
                    break;
                case 2:
                    printf("You approach the patrons and try to strike up a conversation.\n");
                    printf("One of the patrons offers to sell you a weapon. You accept the offer and add the weapon to your inventory.\n");
                    inventory[2] = 1;
                    break;
                case 3:
                    printf("You inspect the tavern. You find a secret passage hidden behind a bookshelf.\n");
                    room = 2;
                    break;
            }
            break;
        case 2:
            printf("You enter the secret passage and find yourself in a hidden room. There is a treasure chest in the center of the room.\n");
            printf("What do you want to do? (1) Open the chest, (2) Search the room.\n");
            scanf("%d", &choice);

            switch (choice)
            {
                case 1:
                    printf("You open the chest and find a gold coin.\n");
                    inventory[0] = 1;
                    break;
                case 2:
                    printf("You search the room and find a hidden key.\n");
                    inventory[1] = 1;
                    break;
            }
            break;
    }

    system("PAUSE");
    return 0;
}