#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

char* nameChange(const char* name) {
    size_t length = strlen(name);
    char* newName = (char*)malloc(length + 1);
    if (!newName) {
        perror("Ошибка выделения памяти");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < length; i++) {
        newName[i] = name[length - i - 1];
    }
    newName[length] = '\0';
    return newName;
}

void createFile(char* oldName, const char* targetDir, int filestat) {
    char *last_slash = strrchr(oldName, '/');
    const char *dirName = (last_slash != NULL) ? last_slash + 1 : oldName;
    char* newName = nameChange(dirName);
    
    char newFilePath[512];  
    snprintf(newFilePath, sizeof(newFilePath), "%s/%s", targetDir, newName);
    
    int oldFile = open(oldName, O_RDONLY);
    int newFile = open(newFilePath, O_WRONLY | O_CREAT | O_TRUNC, filestat);

    if (oldFile == -1 || newFile == -1) {
        perror("Ошибка открытия файла");
        if (oldFile != -1) close(oldFile);
        if (newFile != -1) close(newFile);
        free(newName);
        return;
    }
    
    int buffersize = 1024 * 1024;
    char buffer[buffersize];
    off_t fileSize = lseek(oldFile, 0, SEEK_END);
    off_t remaining = fileSize;
    while (remaining > 0) {
        size_t toRead = (remaining >= buffersize) ? buffersize : remaining;
        remaining -= toRead;
        lseek(oldFile, remaining, SEEK_SET);
        read(oldFile, buffer, toRead); // проверка что возвращает

        for (size_t i = 0; i < toRead / 2; ++i) {
            char tmp = buffer[i];
            buffer[i] = buffer[toRead - i - 1];
            buffer[toRead - i - 1] = tmp;
        }

        write(newFile, buffer, toRead);
    }

    printf("Файл '%s' скопирован в '%s'\n", oldName, newFilePath);

    close(oldFile);
    close(newFile);
    free(newName);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Ошибка ввода аргументов.\n");
        return 1;
    }
    
    char *last_slash = strrchr(argv[1], '/');
    const char *dirName = (last_slash != NULL) ? last_slash + 1 : argv[1];

    printf("Название каталога: %s\n", dirName);
    
    char* reversedDir = nameChange(dirName);
    printf("Перевернутое имя каталога: %s\n", reversedDir);
    
    if (mkdir(reversedDir, 0755) == 0) {
        printf("Каталог '%s' успешно создан\n", reversedDir);
    } else {
        perror("mkdir");
    }
    
    DIR *directory = opendir(dirName);
    if (directory == NULL) {
        perror("Ошибка opendir");
        free(reversedDir);
        return 1;
    }
    
    struct dirent *entry;
    while ((entry = readdir(directory)) != NULL) {
        struct stat file_stat;
        char filePath[512];
        snprintf(filePath, sizeof(filePath), "%s/%s", dirName, entry->d_name);
        if (stat(filePath, &file_stat) == 0) {
            if (S_ISREG(file_stat.st_mode)) {
                createFile(filePath, reversedDir, file_stat.st_mode & 0777);
            }
        } else {
            perror("stat");
        }
    }

    closedir(directory);
    free(reversedDir);
    return 0;
}