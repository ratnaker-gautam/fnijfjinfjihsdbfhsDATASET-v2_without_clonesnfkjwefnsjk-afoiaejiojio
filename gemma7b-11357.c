//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    system("clear");
    system("echo 'Welcome to the Book Nook, my dear reader. Please select an option below:'");
    system("echo '1. Read a Book '");
    system("echo '2. Search for a Book '");
    system("echo '3. Add a Book '");
    system("echo '4. Exit '");

    int choice = 0;
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            system("clear");
            system("echo 'You have chosen to read a book. Please select a book from the list below:'");
            system("echo '1. The Lord of the Flies '");
            system("echo '2. To Kill a Mockingbird '");
            system("echo '3. The Great Gatsby '");
            system("echo '4. Pride and Prejudice '");

            int book_choice = 0;
            scanf("%d", &book_choice);

            switch (book_choice)
            {
                case 1:
                    system("clear");
                    system("echo 'You have chosen to read The Lord of the Flies. Enjoy the book, my dear reader! '");
                    break;
                case 2:
                    system("clear");
                    system("echo 'You have chosen to read To Kill a Mockingbird. Enjoy the book, my dear reader! '");
                    break;
                case 3:
                    system("clear");
                    system("echo 'You have chosen to read The Great Gatsby. Enjoy the book, my dear reader! '");
                    break;
                case 4:
                    system("clear");
                    system("echo 'You have chosen to read Pride and Prejudice. Enjoy the book, my dear reader! '");
                    break;
                default:
                    system("clear");
                    system("echo 'Invalid selection. Please try again. '");
                    break;
            }
            break;
        case 2:
            system("clear");
            system("echo 'You have chosen to search for a book. Please enter the book title:'");
            char book_title[100];
            scanf("%s", book_title);

            system("clear");
            system("echo 'Results for your search:'");
            system("echo '1. The Lord of the Flies '");
            system("echo '2. To Kill a Mockingbird '");
            system("echo '3. The Great Gatsby '");
            system("echo '4. Pride and Prejudice '");

            int result = 0;
            scanf("%d", &result);

            switch (result)
            {
                case 1:
                    system("clear");
                    system("echo 'You have selected The Lord of the Flies. Please enjoy your book, my dear reader. '");
                    break;
                case 2:
                    system("clear");
                    system("echo 'You have selected To Kill a Mockingbird. Please enjoy your book, my dear reader. '");
                    break;
                case 3:
                    system("clear");
                    system("echo 'You have selected The Great Gatsby. Please enjoy your book, my dear reader. '");
                    break;
                case 4:
                    system("clear");
                    system("echo 'You have selected Pride and Prejudice. Please enjoy your book, my dear reader. '");
                    break;
                default:
                    system("clear");
                    system("echo 'Invalid selection. Please try again. '");
                    break;
            }
            break;
        case 3:
            system("clear");
            system("echo 'You have chosen to add a book. Please enter the book title and author:'");
            char book_title1[100];
            scanf("%s", book_title1);

            char author[100];
            scanf("%s", author);

            system("clear");
            system("echo 'Thank you for adding the book, [book_title1], to the library. '");
            break;
        case 4:
            system("clear");
            system("echo 'Thank you for visiting the Book Nook, my dear reader. We hope you enjoyed your time. Please come again soon. '");
            break;
        default:
            system("clear");
            system("echo 'Invalid selection. Please try again. '");
            break;
    }

    return 0;
}