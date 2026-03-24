#ifndef ERRORS_H
#define ERRORS_H

#define MSG_BINARY_INVALID_CHARS  "Двоичное число может содержать только символы 0 и 1"
#define MSG_DECIMAL_INVALID_CHARS "Десятичное число может содержать только цифры 0-9 и знак '-' в начале"
#define MSG_HEX_INVALID_CHARS     "Шестнадцатеричное число может содержать только символы 0-9, A-F"

#define MSG_NONE         "Ошибок нет"
#define MSG_NULL_INPUT   "Поле ввода не может быть пустым"
#define MSG_OUT_OF_RANGE "Число выходит за пределы диапазона 4-байтового знакового целого (-2147483648 до 2147483647)"
#define MSG_MEMORY_ALLOC "Ошибка выделения памяти"
#define MSG_UNKNOWN      "Неизвестная ошибка"

#endif /* ERRORS_H */
