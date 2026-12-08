#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>
#ifdef _WIN32
#include <windows.h>
#endif

int main(void)
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    if (!setlocale(LC_CTYPE, ".UTF8")) return 1;
#else
    if (!setlocale(LC_CTYPE, "")) return 1;
#endif
    char input[256];
    wchar_t word[256];
    puts("Введите слово из чётного числа букв:");
    if (!fgets(input, sizeof input, stdin)) return 1;
    size_t end = strcspn(input, "\r\n");
    if (end == sizeof input - 1) {
        puts("Слишком длинное слово.");
        return 1;
    }
    input[end] = '\0';
    size_t length = mbstowcs(word, input, 256);
    if (length == (size_t)-1 || length == 0 ||
        wcsspn(word, L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
                     L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
                     L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") != length) {
        puts("Введите одно слово из русских или латинских букв.");
        return 1;
    }
    if (length % 2 != 0) {
        puts("В слове нечётное число букв.");
        return 1;
    }
    word[length / 2] = L'\0';
    printf("%ls\n", word);
    return 0;
}
