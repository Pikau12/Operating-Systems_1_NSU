#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>

void create_dir(const char *path) {
    if (mkdir(path, 0755) == -1)
        perror("mkdir");
}

void list_dir(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
        printf("%s\n", entry->d_name);
    closedir(dir);
}

int remove_dir(const char *path) {
    struct stat st;
    if (lstat(path, &st) != 0) {
        perror("lstat");
        return -1;
    }

    if (S_ISDIR(st.st_mode)) {
        DIR *dir = opendir(path);
        if (!dir) {
            perror("opendir");
            return -1;
        }
        struct dirent *entry;
        char fullpath[4096];
        int ret = 0;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;
            snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
            if (remove_dir(fullpath) != 0) {
                ret = -1;
                break;
            }
        }
        closedir(dir);
        if (ret == 0 && rmdir(path) != 0) {
            perror("rmdir");
            ret = -1;
        }
        return ret;
    } else {
        if (unlink(path) != 0) {
            perror("unlink");
            return -1;
        }
        return 0;
    }
}

void create_file(const char *path) {
    int fd = open(path, O_CREAT | O_WRONLY, 0644);
    if (fd == -1) {
        perror("open");  
        return;
    }


    const char *data = "Content";
    ssize_t bytes_written = write(fd, data, strlen(data));  
    if (bytes_written == -1) {
        perror("write");  
    } else {
        printf("Successfully wrote %zd bytes to %s\n", bytes_written, path);
    }

    close(fd);  
}

void read_file(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        perror("fopen");  
        return;
    }
    
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)) {
        fputs(buffer, stdout);  
    }

    if (ferror(fp)) {
        perror("read");  
    }

    fclose(fp);
}

void delete_file(const char *path) {
    if (unlink(path) == -1)
        perror("unlink");
}

void create_symlink(const char *target, const char *linkname) {
    if (symlink(target, linkname) == -1)
        perror("symlink");
}

void read_symlink(const char *path) {
    char buf[1024];
    ssize_t len = readlink(path, buf, sizeof(buf)-1);
    if (len == -1) perror("readlink");
    else {
        buf[len] = '\0';
        printf("%s\n", buf);
    }
}

void read_symlink_target(const char *symlink_path) {
    char real[1024];
    ssize_t len = readlink(symlink_path, real, sizeof(real)-1);
    if (len == -1) {
        perror("readlink");
        return;
    }
    real[len] = '\0';
    read_file(real);
}

void delete_symlink(const char *path) {
    if (unlink(path) == -1)
        perror("unlink");
}

void create_hardlink(const char *target, const char *linkname) {
    if (link(target, linkname) == -1)
        perror("link");
}

void delete_hardlink(const char *path) {
    if (unlink(path) == -1)
        perror("unlink");
}

void print_permissions(const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        perror("stat");
        return;
    }
    printf("Permissions: %o\n", st.st_mode & 0777);
    printf("Hard links: %ld\n", (long)st.st_nlink);
}

void change_permissions(const char *path) {
    printf("Введите новые права в восьмеричном виде (например, 755): ");
    char mode_str[8];
    scanf("%7s", mode_str);
    mode_t mode = strtol(mode_str, NULL, 8);
    if (chmod(path, mode) == -1)
        perror("chmod");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <target>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *action = strrchr(argv[0], '/');
    action = action ? action + 1 : argv[0];

    if (strcmp(action, "mkdir") == 0)
        create_dir(argv[1]);
    else if (strcmp(action, "ls") == 0)
        list_dir(argv[1]);
    else if (strcmp(action, "rmdir") == 0)
        remove_dir(argv[1]);
    else if (strcmp(action, "touch") == 0)
        create_file(argv[1]);
    else if (strcmp(action, "cat") == 0)
        read_file(argv[1]);
    else if (strcmp(action, "rm") == 0)
        delete_file(argv[1]);
    else if (strcmp(action, "lns") == 0 && argc == 3)
        create_symlink(argv[1], argv[2]);
    else if (strcmp(action, "readlink") == 0)
        read_symlink(argv[1]);
    else if (strcmp(action, "readtarget") == 0)
        read_symlink_target(argv[1]);
    else if (strcmp(action, "rmlns") == 0)
        delete_symlink(argv[1]);
    else if (strcmp(action, "ln") == 0 && argc == 3)
        create_hardlink(argv[1], argv[2]);
    else if (strcmp(action, "rmln") == 0)
        delete_hardlink(argv[1]);
    else if (strcmp(action, "stat") == 0)
        print_permissions(argv[1]);
    else if (strcmp(action, "chmod") == 0)
        change_permissions(argv[1]);
    else {
        fprintf(stderr, "Неизвестное действие: %s\n", action);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// проверить ассемблер висячая ссылка   
// почему посли фри область затёрлась 
// где лежат переменные окружения

// чем путь до файла отличается от символьной ссылки
// поправить удаления директории - рекурсию