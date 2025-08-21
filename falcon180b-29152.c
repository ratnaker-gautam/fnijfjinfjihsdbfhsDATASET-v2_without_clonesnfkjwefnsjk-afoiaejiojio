//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EBOOK_TITLE "The Great Gatsby"
#define EBOOK_AUTHOR "F. Scott Fitzgerald"
#define EBOOK_GENRE "Fiction"
#define EBOOK_PUBLISHER "Scribner"
#define EBOOK_YEAR "1925"
#define EBOOK_LANGUAGE "English"
#define EBOOK_FILE "The_Great_Gatsby.txt"
#define EBOOK_FILE_SIZE "1.2 MB"
#define EBOOK_FILE_FORMAT "TXT"
#define EBOOK_FILE_FORMAT_COLOR "\e[1;32m"
#define EBOOK_FILE_FORMAT_RESET "\e[0m"

typedef struct {
    char *title;
    char *author;
    char *genre;
    char *publisher;
    char *year;
    char *language;
    char *file;
    char *file_size;
    char *file_format;
} Ebook;

int main() {
    Ebook ebook = {
       .title = EBOOK_TITLE,
       .author = EBOOK_AUTHOR,
       .genre = EBOOK_GENRE,
       .publisher = EBOOK_PUBLISHER,
       .year = EBOOK_YEAR,
       .language = EBOOK_LANGUAGE,
       .file = EBOOK_FILE,
       .file_size = EBOOK_FILE_SIZE,
       .file_format = EBOOK_FILE_FORMAT_COLOR EBOOK_FILE_FORMAT EBOOK_FILE_FORMAT_RESET
    };

    printf("Ebook Information:\n");
    printf("Title: %s\n", ebook.title);
    printf("Author: %s\n", ebook.author);
    printf("Genre: %s\n", ebook.genre);
    printf("Publisher: %s\n", ebook.publisher);
    printf("Year: %s\n", ebook.year);
    printf("Language: %s\n", ebook.language);
    printf("File: %s\n", ebook.file);
    printf("File Size: %s\n", ebook.file_size);
    printf("File Format: %s\n", ebook.file_format);

    return 0;
}