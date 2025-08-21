//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// virus signature database
char *virus_sigs[] = {
    "EICAR_TEST_FILE",
    "BOOT.COM",
    "AUTORUN.INF",
    "MS08-067.EXE",
    "CONFLICKER.A",
    "STUXNET.EXE",
    "FLAME.DLL",
    "RECON.EXE",
    "DUQU.SYS",
    "KRACK.EXE",
    "MELTDOWN.EXE",
    "SPECTRE.DLL",
    "FortiGuard",
    "Bitdefender",
    "Kaspersky",
    "Norton",
    "McAfee",
    "Trend Micro",
    "ESET",
    "Avira",
    "AVG",
    "Symantec",
    "Sophos",
    "F-Secure",
    "Panda Security",
    "Qihoo 360",
    "Alibaba Group",
    "Tencent",
    "Baidu",
    "360 Security",
    "Kingsoft",
    "QQ International",
    "AhnLab",
    "Dr.Web",
    "ArcaBit",
    "Malwarebytes",
    "Comodo",
    "ZoneAlarm",
    "Webroot",
    "G Data Software",
    "Avast",
    "Lavasoft",
    "Norman",
    "Trend Micro",
    "Panda Security",
    "Qihoo 360",
    "Alibaba Group",
    "Tencent",
    "Baidu",
    "360 Security",
    "Kingsoft",
    "QQ International",
    "AhnLab",
    "Dr.Web",
    "ArcaBit",
    "Malwarebytes",
    "Comodo",
    "ZoneAlarm",
    "Webroot",
    "G Data Software",
    "Avast",
    "Lavasoft",
    "Norman",
    "Sophos",
    "F-Secure",
    "Panda Security",
    "Qihoo 360",
    "Alibaba Group",
    "Tencent",
    "Baidu",
    "360 Security",
    "Kingsoft",
    "QQ International",
    "AhnLab",
    "Dr.Web",
    "ArcaBit",
    "Malwarebytes",
    "Comodo",
    "ZoneAlarm",
    "Webroot",
    "G Data Software",
    "Avast",
    "Lavasoft",
    "Norman",
    "Eicar",
    "Win32/Sality",
    "Win32/Conficker",
    "Win32/Stuxnet",
    "Win32/Duqu",
    "Win32/Kracken",
    "Win32/Meltdown",
    "Win32/Spectre",
    "Linux/Stuxnet",
    "Linux/Duqu",
    "Linux/Kracken",
    "Linux/Meltdown",
    "Linux/Spectre"
};

// function to scan a file for viruses
int scan_file(char *filename) {
    FILE *fp;
    char buffer[1024];
    int i;

    // open the file
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // read the file into a buffer
    fread(buffer, 1024, 1, fp);

    // close the file
    fclose(fp);

    // scan the buffer for viruses
    for (i = 0; i < sizeof(virus_sigs) / sizeof(char *); i++) {
        if (strstr(buffer, virus_sigs[i]) != NULL) {
            printf("Virus found: %s\n", virus_sigs[i]);
            return 1;
        }
    }

    // no virus found
    return 0;
}

// main function
int main(int argc, char *argv[]) {
    int i;

    // scan all the files specified on the command line
    for (i = 1; i < argc; i++) {
        if (scan_file(argv[i]) != 0) {
            printf("File %s is infected\n", argv[i]);
        } else {
            printf("File %s is clean\n", argv[i]);
        }
    }

    return 0;
}