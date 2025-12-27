#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // Проверка количества аргументов: программа должна получить имя файла
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <имя_файла>\n", argv[0]);
        return 1;
    }
    
    // Открытие файла для записи (режим "w" - write)
    FILE *file = fopen(argv[1], "w");
    if (file == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }
    
    printf("Вводите символы. Для завершения ввода нажмите Ctrl+F\n");
    
    int ch;             // Переменная для хранения считанного символа
    int char_count = 0; // Счетчик записанных символов
    
    // Чтение символов из стандартного ввода (stdin) пока не EOF
    while ((ch = fgetc(stdin)) != EOF) {
        // Проверка на Ctrl+F (ASCII код 6)
        if (ch == 6) {
            printf("Обнаружено сочетание Ctrl+F. Завершение ввода.\n");
            break;
        }
        
        // Запись символа в файл
        if (fputc(ch, file) == EOF) {
            perror("Ошибка записи в файл");
            fclose(file);
            return 1;
        }
        char_count++; // Увеличиваем счетчик символов
    }
    
    // Закрытие файла
    if (fclose(file) != 0) {
        perror("Ошибка закрытия файла");
        return 1;
    }
    
    // Вывод результатов
    printf("Запись завершена. Записано символов: %d\n", char_count);
    printf("Файл: %s\n", argv[1]);
    
    return 0;
}
