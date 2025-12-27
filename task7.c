#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_FILES 1000
#define MAX_PATH 4096

// Структура для хранения информации о файле
struct FileInfo {
    char path[MAX_PATH];  // Полный путь к файлу
    char name[256];       // Имя файла
    off_t size;           // Размер файла
};

// Функция сравнения для сортировки по размеру
int compare_by_size(const void *a, const void *b) {
    struct FileInfo *file_a = (struct FileInfo *)a;
    struct FileInfo *file_b = (struct FileInfo *)b;
    
    if (file_a->size < file_b->size) return -1;
    if (file_a->size > file_b->size) return 1;
    return 0;
}

// Функция сравнения для сортировки по имени
int compare_by_name(const void *a, const void *b) {
    struct FileInfo *file_a = (struct FileInfo *)a;
    struct FileInfo *file_b = (struct FileInfo *)b;
    
    return strcmp(file_a->name, file_b->name);
}

// Рекурсивная функция сбора информации о файлах
int collect_files(const char *dir_path, struct FileInfo *files, int *count) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
    char full_path[MAX_PATH];
    
    dir = opendir(dir_path);
    if (dir == NULL) {
        fprintf(stderr, "Ошибка открытия каталога '%s': %s\n", 
                dir_path, strerror(errno));
        return 0;
    }
    
    while ((entry = readdir(dir)) != NULL) {
        // Пропускаем . и ..
        if (strcmp(entry->d_name, ".") == 0 || 
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        // Формируем полный путь
        snprintf(full_path, sizeof(full_path), "%s/%s", 
                 dir_path, entry->d_name);
        
        // Получаем информацию о файле/каталоге
        if (stat(full_path, &file_stat) != 0) {
            fprintf(stderr, "Ошибка stat для '%s': %s\n",
                    full_path, strerror(errno));
            continue;
        }
        
        if (S_ISDIR(file_stat.st_mode)) {
            // Рекурсивный обход подкаталога
            if (!collect_files(full_path, files, count)) {
                closedir(dir);
                return 0;
            }
        } else if (S_ISREG(file_stat.st_mode)) {
            // Добавляем информацию о файле в массив
            if (*count >= MAX_FILES) {
                fprintf(stderr, "Превышен максимальный количество файлов (%d)\n", 
                        MAX_FILES);
                closedir(dir);
                return 0;
            }
            
            strncpy(files[*count].path, full_path, MAX_PATH);
            strncpy(files[*count].name, entry->d_name, 256);
            files[*count].size = file_stat.st_size;
            (*count)++;
        }
    }
    
    closedir(dir);
    return 1;
}

// Функция копирования файла
int copy_file(const char *src, const char *dst) {
    FILE *src_file, *dst_file;
    int ch;
    
    src_file = fopen(src, "rb");
    if (src_file == NULL) {
        fprintf(stderr, "Ошибка открытия исходного файла '%s': %s\n",
                src, strerror(errno));
        return 0;
    }
    
    dst_file = fopen(dst, "wb");
    if (dst_file == NULL) {
        fprintf(stderr, "Ошибка открытия целевого файла '%s': %s\n",
                dst, strerror(errno));
        fclose(src_file);
        return 0;
    }
    
    // Копирование содержимого посимвольно
    while ((ch = fgetc(src_file)) != EOF) {
        if (fputc(ch, dst_file) == EOF) {
            fprintf(stderr, "Ошибка записи в файл '%s': %s\n",
                    dst, strerror(errno));
            fclose(src_file);
            fclose(dst_file);
            return 0;
        }
    }
    
    fclose(src_file);
    fclose(dst_file);
    
    return 1;
}

int main(int argc, char *argv[]) {
    // Проверка количества аргументов
    if (argc != 4) {
        fprintf(stderr, "Использование: %s <исходный_каталог> <критерий> <целевой_каталог>\n", argv[0]);
        fprintf(stderr, "Критерии:\n");
        fprintf(stderr, "  1 - сортировка по размеру\n");
        fprintf(stderr, "  2 - сортировка по имени\n");
        return 1;
    }
    
    char *source_dir = argv[1];
    int criterion = atoi(argv[2]);
    char *target_dir = argv[3];
    
    if (criterion != 1 && criterion != 2) {
        fprintf(stderr, "Ошибка: критерий должен быть 1 или 2\n");
        return 1;
    }
    
    // Проверка существования исходного каталога
    struct stat dir_stat;
    if (stat(source_dir, &dir_stat) != 0 || !S_ISDIR(dir_stat.st_mode)) {
        fprintf(stderr, "Ошибка: исходный каталог '%s' не существует\n", 
                source_dir);
        return 1;
    }
    
    // Создание целевого каталога
    if (mkdir(target_dir, 0755) != 0 && errno != EEXIST) {
        fprintf(stderr, "Ошибка создания каталога '%s': %s\n",
                target_dir, strerror(errno));
        return 1;
    }
    
    printf("Начало обработки каталога: %s\n", source_dir);
    printf("Критерий сортировки: %s\n", 
           criterion == 1 ? "по размеру" : "по имени");
    printf("Целевой каталог: %s\n\n", target_dir);
    
    // Сбор информации о файлах
    struct FileInfo files[MAX_FILES];
    int file_count = 0;
    
    printf("Сбор информации о файлах...\n");
    if (!collect_files(source_dir, files, &file_count)) {
        return 1;
    }
    
    printf("Найдено файлов: %d\n\n", file_count);
    
    if (file_count == 0) {
        printf("Файлы не найдены.\n");
        return 0;
    }
    
    // Сортировка файлов
    printf("Сортировка файлов...\n");
    if (criterion == 1) {
        qsort(files, file_count, sizeof(struct FileInfo), compare_by_size);
    } else {
        qsort(files, file_count, sizeof(struct FileInfo), compare_by_name);
    }
    
    // Копирование файлов в целевой каталог
    printf("\nКопирование файлов:\n");
    
    for (int i = 0; i < file_count; i++) {
        char target_path[MAX_PATH];
        snprintf(target_path, sizeof(target_path), "%s/%s", 
                 target_dir, files[i].name);
        
        // Вывод информации перед копированием
        printf("Путь: %s\n", files[i].path);
        printf("Имя: %s\n", files[i].name);
        printf("Размер: %ld байт\n", files[i].size);
        
        if (copy_file(files[i].path, target_path)) {
            printf("Статус: успешно скопирован\n");
        } else {
            printf("Статус: ошибка при копировании\n");
        }
        
        printf("\n");
    }
    
    printf("Обработка завершена.\n");
    printf("Скопировано файлов: %d\n", file_count);
    
    return 0;
}
