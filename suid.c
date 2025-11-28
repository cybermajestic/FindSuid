#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>

void check_suid(const char *path) {
    struct stat st;
    if (lstat(path, &st) == -1) {
        perror("lstat");
        return;
    }

    if (S_ISREG(st.st_mode) && (st.st_mode & S_ISUID)) {
        printf("%s\n", path);
    }
}

void traverse_directory(const char *base_path) {
    DIR *dir = opendir(base_path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", base_path, entry->d_name);

        if (entry->d_type == DT_DIR) {
            traverse_directory(path);
        } else if (entry->d_type == DT_LNK) {
            // Проверяем куда ведет симлинк
            check_suid(path);
        } else if (entry->d_type == DT_REG) {
            check_suid(path);
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *root_path = (argc > 1) ? argv[1] : "/";

    printf("SUID files found:\n");
    traverse_directory(root_path);

    return 0;
}
