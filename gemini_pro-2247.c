//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char *ascii[] = {
    "                                                                                                                         ",
    "                                              ___           __                                                                                       ",
    "                                            .`   '.         /.-'-.                                                                                     ",
    "                                           /     '.      / /--==|                                                                                    ",
    "                                           |     / /     / /    /|                                                                                   ",
    "                   o_                    `-.-',' |    / /    / |                                                                                  ",
    "        ,          ||                   ,--'   |    / |    / /                                                                                 ",
    "   /o_ .-'|         ||   ,-.            (   ,--'     / |   / /                                                                                ",
    " /   \ \ .-.       ||   (   )           '. '--.      / |  / /                                                                               ",
    "/     `\ `-|       ||    `-'            /    / /     / / / /                                                                              ",
    "/        | |      ||                   |   / /      / / / /                                                                             ",
    "|__      | |      ||                   |  / /      / / / /                                                                            ",
    "   `\    /| |      ||                   | / /       / / / /                                                                           ",
    "     |  / | |      ||                   |/ /        / / / /                                                                          ",
    "     | /  | |      ||                   | |         / / / /                                                                         ",
    "     |/   | |      ||                   | |         / / / /                                                                        ",
    "          | |      ||                   | |        / / / /                                                                       ",
    "          | |      ||                   | |        / / / /                                                                      ",
    "            | |     \\                  | |        / / / /                                                                     ",
    "            | |      \\       ,        | |       / / / /                                                                    ",
    "            | |       \\     /         | |       / / / /                                                                  ",
    "            | |        \\   /          | |      / / / /                                                                ",
    "            | |         \\|           | |      / / / /                                                               ",
    "            | |          \\           | |     / / / /                                                             ",
    "            | |           \\          | |     / / / /                                                            ",
    "            | |            \\         | |     / / / /                                                           ",
    "            | |             \\        | |     / / / /                                                          ",
    "            | |              \\       | |    / / / /                                                         ",
    "            | |               \\      | |    / / / /                                                        ",
    "            | |                \\     | |   / / / /                                                       ",
    "            | |                 \\    | |  / / / /                                                      ",
    "            | |                  \\   | | / / / /                                                     ",
    "            | |                   \\  | |/ / / /                                                    ",
    "          ,--\\ |                   \\ |/ / / /                                                 ",
    "         /    '--                   '--/ / / /                                                ",
    "                                     / / / /                                               ",
    "                                     / / / /                                              ",
    "                                     / / / /                                             ",
    "                                     / / / /                                            ",
    "                                     / / / /                                           ",
    "                                     / / / /                                          ",
    "                                     / / / /                                         ",
    "                                     / / / /                                        ",
    "                                     / / / /                                       ",
    "                                     / / / /                                      ",
    "                                     / / / /                                     ",
    "                                     / / / /                                    ",
    "                                     / / / /                                   ",
    "                                     / / / /                                  ",
    "                                     / / / /                                 ",
    "                                     / / / /                                ",
    "                                     / / / /                              ",
    "                                     / / / /                             ",
    "                                     / / / /                            ",
    "                                     / / / /                           ",
    "                                     / / / /                          ",
    "                                     / / / /                         ",
    "                                     / / / /                        ",
    "                                     / / / /                       ",
    "                                     / / / /                      ",
    "                                     / / / /                     ",
    "                                     / / / /                    ",
    "                                     / / / /                   ",
    "                                     / / / /                  ",
    "                                     / / / /                   ",
    "                                     / / / /                               ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                ",
    "                                     / / / /                                "
};

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <image.bmp>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening image file.\n");
        return 1;
    }

    unsigned char header[54];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        printf("Error reading image header.\n");
        fclose(fp);
        return 1;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: Not a BMP image file.\n");
        fclose(fp);
        return 1;
    }

    unsigned int width = *(unsigned int *)&header[18];
    unsigned int height = *(unsigned int *)&header[22];
    unsigned short int bits_per_pixel = *(unsigned short int *)&header[28];
    unsigned int data_offset = *(unsigned int *)&header[10];

    if (bits_per_pixel != 8) {
        printf("Error: Only 8-bit grayscale images are supported.\n");
        fclose(fp);
        return 1;
    }

    fseek(fp, data_offset, SEEK_SET);

    unsigned char *data = malloc(width * height);
    if (fread(data, width * height, 1, fp) != 1) {
        printf("Error reading image data.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = data[y * width + x] / 32;
            printf("%s", ascii[index]);
        }
        printf("\n");
    }

    free(data);

    return 0;
}