//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice;
    char name[20];
    printf("Welcome, traveler. Please enter your name: ");
    scanf("%s", name);

    printf("Greetings, %s. You find yourself in a mysterious forest. Three paths lie before you:\n", name);
    printf("Path 1: The path of mystery, shrouded in an eerie fog.\n");
    printf("Path 2: The path of courage, lined with vibrant flowers.\n");
    printf("Path 3: The path of wisdom, marked with ancient stones.\n");

    printf("Please choose a path number: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("You choose the path of mystery and begin to walk through the fog. The air is thick with the scent of decay and anticipation. As you travel, you encounter a sinister creature that challenges you to a duel. Do you accept the challenge? (Y/N): ");
            scanf(" %c", &choice);

            if (choice == 'Y')
            {
                printf("You fight bravely against the creature, but ultimately, it defeats you. You are left with nothing but your wits and the memories of your journey. The end.\n");
            }
            else
            {
                printf("You flee from the creature, and it disappears into the fog. You continue your journey, but the feeling of dread remains. The end.\n");
            }
            break;

        case 2:
            printf("You choose the path of courage and begin to walk through the flowers. The air is sweet and refreshing. As you travel, you encounter a wise old tree that offers you guidance and wisdom. Do you accept the tree's wisdom? (Y/N): ");
            scanf(" %c", &choice);

            if (choice == 'Y')
            {
                printf("You listen to the tree's wisdom and gain insights into your journey. You find strength and courage within yourself, and you continue your journey with renewed purpose. The end.\n");
            }
            else
            {
                printf("You reject the tree's wisdom and continue on your own path. You eventually reach a clearing, where you find a radiant stone structure. Do you explore the structure? (Y/N): ");
                scanf(" %c", &choice);

                if (choice == 'Y')
                {
                    printf("You explore the structure and discover hidden treasures and secrets. You have completed your journey, and the forest fades away behind you. The end.\n");
                }
                else
                {
                    printf("You leave the clearing and continue your journey, but you never forget your time in the forest. The end.\n");
                }
            }
            break;

        case 3:
            printf("You choose the path of wisdom and begin to walk through the stones. The air is cool and calm. As you travel, you encounter a ancient tomb. Do you explore the tomb? (Y/N): ");
            scanf(" %c", &choice);

            if (choice == 'Y')
            {
                printf("You explore the tomb and discover ancient secrets and forgotten knowledge. You have completed your journey and gained wisdom from your experiences. The end.\n");
            }
            else
            {
                printf("You leave the tomb and continue your journey, but you never forget your time in the forest. The end.\n");
            }
            break;

        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    return 0;
}