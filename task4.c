#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // Проверка количества аргументов
    if (argc != 3) {
        fprintf(stderr, "Использование: %s <имя_файла> <N>\n", argv[0]);
        fprintf(stderr, "N = 0 - вывод сплошным текстом\n");
        fprintf(stderr, "N > 0 - вывод по N строк с паузой\n");
        return 1;
    }
    
    char *filename = argv[1];
    int n = atoi(argv[2]);
    
    if (n < 0) {
        fprintf(stderr, "Ошибка: N должно быть >= 0\n");
        return 1;
    }
    
    // Открытие файла для чтения
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }
    
    printf("Содержимое файла '%s':\n", filename);
    
    int ch;             // Текущий символ
    int line_count = 0; // Счетчик строк
    int char_count = 0; // Счетчик символов
    int lines_in_group = 0; // Счетчик строк в текущей группе
    
    // Чтение файла посимвольно
    while ((ch = fgetc(file)) != EOF) {
        // Вывод символа на экран
        putc(ch, stdout);
        char_count++;
        
        // Если символ - перевод строки, увеличиваем счетчик строк
        if (ch == '\n') {
            line_count++;
            lines_in_group++;
            
            // Если N > 0 и вывели N строк, ждем нажатия клавиши
            if (n > 0 && lines_in_group >= n) {
                printf("Нажмите Enter для продолжения");
                getchar(); // Ожидание нажатия Enter
                lines_in_group = 0; // Сброс счетчика для новой группы
            }
        }
    }
    
    // Закрытие файла
    if (fclose(file) != 0) {
        perror("Ошибка закрытия файла");
        return 1;
    }
    
    // Вывод статистики
    printf("\nВывод завершен.\n");
    printf("Всего строк: %d\n", line_count);
    printf("Всего символов: %d\n", char_count);
    
    return 0;
}
