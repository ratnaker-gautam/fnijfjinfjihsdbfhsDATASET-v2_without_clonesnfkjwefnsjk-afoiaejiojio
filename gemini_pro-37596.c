//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: romantic
// In the realm of digital whispers, where secrets reside,
// I, a humble scribe, shall weave a tale of love and insight.

#include <stdio.h>
#include <string.h>

typedef enum { INFO, WARN, ERROR } LogLevel;

struct LogEntry {
    LogLevel level;
    char* message;
};

struct LogFile {
    char* name;
    FILE* file;
};

void log(struct LogFile* logFile, LogLevel level, char* message) {
    FILE* file = logFile->file;
    const char* levelName;
    switch (level) {
    case INFO:
        levelName = "INFO";
        break;
    case WARN:
        levelName = "WARN";
        break;
    case ERROR:
        levelName = "ERROR";
        break;
    }
    fprintf(file, "[%s] %s\n", levelName, message);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file_name>\n", argv[0]);
        return 1;
    }

    char* logFileName = argv[1];
    struct LogFile logFile;
    logFile.name = logFileName;
    logFile.file = fopen(logFileName, "a");
    if (logFile.file == NULL) {
        perror("Could not open log file");
        return 1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char* message = buffer;
        LogLevel level = INFO;
        if (strstr(message, "ERROR") != NULL) {
            level = ERROR;
        } else if (strstr(message, "WARN") != NULL) {
            level = WARN;
        }
        log(&logFile, level, message);
    }

    fclose(logFile.file);
    return 0;
}