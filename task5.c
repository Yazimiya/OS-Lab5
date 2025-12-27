#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Проверка количества аргументов
    if (argc != 3) {
        fprintf(stderr, "Использование: %s <исходный_файл> <целевой_файл>\n", argv[0]);
        return 1;
    }
    
    char *src_filename = argv[1];
    char *dst_filename = argv[2];
    
    // Открытие исходного файла для чтения
    FILE *src_file = fopen(src_filename, "r");
    if (src_file == NULL) {
        perror("Ошибка открытия исходного файла");
        return 1;
    }
    
    // Получение информации о правах доступа исходного файла
    struct stat file_stat;
    if (stat(src_filename, &file_stat) != 0) {
        perror("Ошибка получения информации о файле");
        fclose(src_file);
        return 1;
    }
    
    // Открытие целевого файла для записи
    FILE *dst_file = fopen(dst_filename, "w");
    if (dst_file == NULL) {
        perror("Ошибка открытия целевого файла");
        fclose(src_file);
        return 1;
    }
    
    int ch;
    long byte_count = 0;
    
    // Копирование содержимого посимвольно
    while ((ch = fgetc(src_file)) != EOF) {
        if (fputc(ch, dst_file) == EOF) {
            perror("Ошибка записи в целевой файл");
            fclose(src_file);
            fclose(dst_file);
            return 1;
        }
        byte_count++;
    }
    
    // Закрытие файлов
    if (fclose(src_file) != 0) {
        perror("Ошибка закрытия исходного файла");
        fclose(dst_file);
        return 1;
    }
    
    if (fclose(dst_file) != 0) {
        perror("Ошибка закрытия целевого файла");
        return 1;
    }
    
    // Копирование прав доступа
    if (chmod(dst_filename, file_stat.st_mode) != 0) {
        perror("Ошибка копирования прав доступа");
        return 1;
    }
    
    printf("Копирование завершено. Скопировано байт: %ld\n", byte_count);
    
    return 0;
}
