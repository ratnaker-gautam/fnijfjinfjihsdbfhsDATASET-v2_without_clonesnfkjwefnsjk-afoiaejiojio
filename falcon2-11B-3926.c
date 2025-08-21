//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 100
#define MAX_TEXT_LEN 1000

void summarize(char* text) {
    int num_lines = 0;
    int num_chars = 0;
    char* summary = (char*) malloc(MAX_TEXT_LEN * sizeof(char));
    char* line = (char*) malloc(MAX_LINE_LEN * sizeof(char));

    while (text[num_chars]!= '\0') {
        if (text[num_chars] == '\n') {
            num_lines++;
            if (num_lines == 1) {
                strcpy(line, text);
            } else {
                strcat(line, " ");
                strcat(line, text);
            }
            num_chars = 0;
        } else {
            num_chars++;
        }
    }

    strcat(summary, "Summary: ");
    strcat(summary, line);

    printf("%s\n", summary);

    free(line);
    free(summary);
}

int main() {
    char* text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Duis nec \
        luctus nisi. Aliquam bibendum, dolor ac eleifend iaculis, justo odio \
        sem, hendrerit eget quam eget, porttitor tortor. Mauris sed orci eros, \
        nec aliquet neque. Donec quis ex et erat lacinia faucibus. Pellentesque \
        ut metus. Sed tincidunt, purus in mattis iaculis, sapien ex interdum \
        quam, id consequat nisi arcu sed nibh. Sed viverra, felis ut pretium \
        vehicula, dolor ipsum scelerisque enim, eget lacinia erat purus et velit. \
        Morbi auctor felis non elit pulvinar, nec accumsan lorem pretium. Donec \
        at elit nec nisi iaculis bibendum. Maecenas luctus fringilla nisi. \
        Vivamus eleifend, justo sit amet lobortis varius, tortor odio \
        euismod sapien, eget porta ex augue eget sapien. Morbi in justo sit amet \
        est tincidunt varius. Integer in velit nec nibh mattis pharetra. Phasellus \
        et tellus vel arcu blandit bibendum. In hac habitasse platea dictumst.";

    summarize(text);

    return 0;
}