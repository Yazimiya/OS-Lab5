#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    char current_dir[1024];
    
    // Получение текущего рабочего каталога
    if (getcwd(current_dir, sizeof(current_dir)) == NULL) {
        perror("Ошибка получения текущего каталога");
        return 1;
    }
    
    // Вывод содержимого текущего каталога
    printf("Содержимое текущего каталога (%s):\n", current_dir);
    
    DIR *dir = opendir(current_dir);
    if (dir == NULL) {
        perror("Ошибка открытия текущего каталога");
        return 1;
    }
    
    struct dirent *entry;
    struct stat file_stat;
    char full_path[2048];
    
    printf("%-30s %-15s %-10s\n", "Имя", "Тип", "Размер (байт)");
    printf("-------------------------------------------------\n");
    
    while ((entry = readdir(dir)) != NULL) {
        // Пропускаем записи . и ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        // Формируем полный путь к файлу
        snprintf(full_path, sizeof(full_path), "%s/%s", current_dir, entry->d_name);
        
        // Получаем информацию о файле
        if (stat(full_path, &file_stat) != 0) {
            fprintf(stderr, "Ошибка stat для '%s': %s\n", full_path, strerror(errno));
            continue;
        }
        
        // Определяем тип файла
        char *type;
        if (S_ISREG(file_stat.st_mode)) {
            type = "Обычный файл";
        } else if (S_ISDIR(file_stat.st_mode)) {
            type = "Каталог";
        } else if (S_ISLNK(file_stat.st_mode)) {
            type = "Символическая ссылка";
        } else {
            type = "Другой";
        }
        
        // Выводим информацию
        printf("%-30s %-15s %-10ld\n", 
               entry->d_name, type, file_stat.st_size);
    }
    
    if (closedir(dir) != 0) {
        perror("Ошибка закрытия каталога");
        return 1;
    }
    
    printf("\n");
    
    // Вывод содержимого заданного каталога (если указан)
    if (argc >= 2) {
        char *specified_dir = argv[1];
        
        printf("Содержимое заданного каталога (%s):\n", specified_dir);
        
        dir = opendir(specified_dir);
        if (dir == NULL) {
            fprintf(stderr, "Ошибка открытия каталога '%s': %s\n", 
                    specified_dir, strerror(errno));
            return 1;
        }
        
        printf("%-30s %-15s %-10s\n", "Имя", "Тип", "Размер (байт)");
        printf("-------------------------------------------------\n");
        
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            
            snprintf(full_path, sizeof(full_path), "%s/%s", specified_dir, entry->d_name);
            
            if (stat(full_path, &file_stat) != 0) {
                fprintf(stderr, "Ошибка stat для '%s': %s\n", full_path, strerror(errno));
                continue;
            }
            
            char *type;
            if (S_ISREG(file_stat.st_mode)) {
                type = "Обычный файл";
            } else if (S_ISDIR(file_stat.st_mode)) {
                type = "Каталог";
            } else if (S_ISLNK(file_stat.st_mode)) {
                type = "Символическая ссылка";
            } else {
                type = "Другой";
            }
            
            printf("%-30s %-15s %-10ld\n", 
                   entry->d_name, type, file_stat.st_size);
        }
        
        if (closedir(dir) != 0) {
            perror("Ошибка закрытия каталога");
            return 1;
        }
    } else {
        printf("Для вывода другого каталога укажите его путь как аргумент.\n");
        printf("Пример: %s /home\n", argv[0]);
    }
    
    return 0;
}
