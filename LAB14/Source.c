#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <stdlib.h>

int main(void)
{
    setlocale(LC_ALL, ".UTF8");

    char imya_vvod[100], stroka_vvod[1200];
    wchar_t imya[32], privet[64], stroka[300];
    wchar_t rez[300], temp[300];
    int i, j, dlina, nachalo, znak;

    /* Задание 1 */
    wprintf(L"Задание 1\nВведите имя: ");
    if (scanf("%99s", imya_vvod) != 1) return 0;
    mbstowcs(imya, imya_vvod, 31);
    imya[31] = L'\0';

    wcscpy(privet, L"Привет, ");
    wcscat(privet, imya);
    wprintf(L"%ls\n", privet);

    /* 1.2: имя заглавными буквами */
    wcscpy(temp, imya);
    for (i = 0; temp[i] != L'\0'; ++i)
        temp[i] = towupper(temp[i]);
    wprintf(L"Имя заглавными: %ls\n", temp);

    /* 1.3: довести длину приветствия до 40 символов */
    wcscpy(privet, L"Привет, ");
    wcscat(privet, imya);
    dlina = (int)wcslen(privet);
    while (dlina < 40) privet[dlina++] = L'!';
    privet[dlina] = L'\0';
    wprintf(L"Длина приветствия 40: %ls\n", privet);

    /* Задание 2 */
    wprintf(L"\nЗадание 2\n");
    dlina = (int)wcslen(imya);

    /* 1. Удвоить последнюю букву */
    wcscpy(rez, imya);
    if (dlina > 0) { rez[dlina] = imya[dlina - 1]; rez[dlina + 1] = L'\0'; }
    wprintf(L"1) Привет, %ls!\n", rez);

    /* 2. Первая строчная, остальные заглавные */
    wcscpy(rez, imya);
    for (i = 0; i < dlina; ++i)
        rez[i] = i == 0 ? towlower(rez[i]) : towupper(rez[i]);
    wprintf(L"2) Привет, %ls!\n", rez);

    /* 3. Поменять местами две первые буквы */
    wcscpy(rez, imya);
    if (dlina >= 2) { rez[0] = imya[1]; rez[1] = imya[0]; }
    wprintf(L"3) Привет, %ls!\n", rez);

    /* 4. Поставить подчёркивание перед последней буквой */
    for (i = 0; i < dlina - 1; ++i) rez[i] = imya[i];
    if (dlina > 0) { rez[dlina - 1] = L'_'; rez[dlina] = imya[dlina - 1]; }
    rez[dlina > 0 ? dlina + 1 : 0] = L'\0';
    wprintf(L"4) Привет, %ls!\n", rez);

    /* 5. Вывести наоборот */
    for (i = 0; i < dlina; ++i) rez[i] = imya[dlina - 1 - i];
    rez[dlina] = L'\0';
    wprintf(L"5) Привет, %ls!\n", rez);

    /* 6. Удалить вторую букву */
    for (i = 0, j = 0; i < dlina; ++i)
        if (i != 1) rez[j++] = imya[i];
    rez[j] = L'\0';
    wprintf(L"6) Привет, %ls!\n", rez);

    /* 7. Первую половину сделать строчной, вторую заглавной */
    for (i = 0; i < dlina; ++i)
        rez[i] = i < dlina / 2 ? towlower(imya[i]) : towupper(imya[i]);
    rez[dlina] = L'\0';
    wprintf(L"7) Привет, %ls!\n", rez);

    /* 8. Оставить первые три буквы и многоточие */
    j = dlina < 3 ? dlina : 3;
    for (i = 0; i < j; ++i) rez[i] = imya[i];
    wcscpy(rez + j, L"...");
    wprintf(L"8) Привет, %ls!\n", rez);

    /* 9. Добавить пробел после каждой буквы */
    for (i = 0, j = 0; i < dlina; ++i) { rez[j++] = imya[i]; rez[j++] = L' '; }
    rez[j] = L'\0';
    wprintf(L"9) Привет, %ls!\n", rez);

    /* 10. Заменить букву а на @ */
    wcscpy(rez, imya);
    for (i = 0; rez[i] != L'\0'; ++i)
        if (rez[i] == L'а') rez[i] = L'@';
    wprintf(L"10) Привет, %ls!\n", rez);

    /* 11. Заменить предпоследнюю букву тире */
    wcscpy(rez, imya);
    if (dlina >= 2) rez[dlina - 2] = L'-';
    wprintf(L"11) Привет, %ls!\n", rez);

    /* 12. Утроить первую заглавную букву */
    wcscpy(rez, imya);
    for (i = 0; i < dlina; ++i) {
        if (iswupper(imya[i])) {
            for (j = dlina; j > i; --j) rez[j + 1] = rez[j - 1];
            rez[i + 1] = imya[i];
            rez[i + 2] = imya[i];
            rez[dlina + 2] = L'\0';
            break;
        }
    }
    wprintf(L"12) Привет, %ls!\n", rez);

    /* Задание 3, вариант 5: удалить первую букву каждого слова */
    wprintf(L"\nДомашнее задание, вариант 5\nВведите предложение: ");
    while ((znak = getchar()) != '\n' && znak != EOF) {}
    if (znak == EOF || fgets(stroka_vvod, sizeof stroka_vvod, stdin) == NULL)
        return 0;
    mbstowcs(stroka, stroka_vvod, 299);
    stroka[299] = L'\0';
    stroka[wcscspn(stroka, L"\n")] = L'\0';

    for (i = 0, j = 0, nachalo = 1; stroka[i] != L'\0'; ++i) {
        if (iswspace(stroka[i])) {
            rez[j++] = stroka[i];
            nachalo = 1;
        }
        else if (nachalo) {
            nachalo = 0;
        }
        else {
            rez[j++] = stroka[i];
        }
    }
    rez[j] = L'\0';
    wprintf(L"Результат: %ls\n", rez);

    return 0;
}
