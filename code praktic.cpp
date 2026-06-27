#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

/*
 * Сортировка выбором по возрастанию.
 * Возвращает число перестановок (обменов).
 * Через comparisons — число сравнений.
 */
int selection_sort_asc(int* arr, int n, long long* comparisons) {
    int swaps = 0;
    *comparisons = 0;

    for (int i = 0; i < n - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < n; ++j) {
            (*comparisons)++;
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int tmp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = tmp;
            swaps++;
        }
    }
    return swaps;
}

/*
 * Сортировка выбором по убыванию (отдельная функция, без разворота).
 * Логика: на каждом шаге ищем МАКСИМАЛЬНЫЙ элемент и ставим его в начало.
 */
int selection_sort_desc(int* arr, int n, long long* comparisons) {
    int swaps = 0;
    *comparisons = 0;

    for (int i = 0; i < n - 1; ++i) {
        int max_index = i;
        for (int j = i + 1; j < n; ++j) {
            (*comparisons)++;
            if (arr[j] > arr[max_index]) {
                max_index = j;
            }
        }
        if (max_index != i) {
            int tmp = arr[i];
            arr[i] = arr[max_index];
            arr[max_index] = tmp;
            swaps++;
        }
    }
    return swaps;
}

void generate_random(int* arr, int n) {
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() - rand();  // числа в широком диапазоне
    }
}

void generate_ascending(int* arr, int n) {
    arr[0] = rand();
    for (int i = 1; i < n; ++i) {
        arr[i] = arr[i - 1] + (rand() % 100) + 10;  // строго возрастает
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    FILE* f_in, * f_out;
    int size;
    int* array = NULL;
    char ch;

    do {
        system("cls");
        printf("МЕНЮ:\n");
        printf("1 - Сортировка случайных значений по возрастанию\n");
        printf("2 - Сортировка случайных значений по убыванию\n");
        printf("3 - Сортировка возрастающего массива по убыванию\n");
        printf("4 - Сортировка возрастающего массива по возрастанию\n");
        printf("ESC - выход\n");

        ch = _getch();

        switch (ch) {
        case '1': {
            system("cls");
            printf("Введите количество элементов массива: ");
            if (scanf("%d", &size) != 1 || size <= 0) {
                printf("Ошибка: неверный размер.\n");
                system("pause");
                break;
            }

            array = (int*)malloc(size * sizeof(int));
            if (!array) {
                printf("Ошибка выделения памяти.\n");
                system("pause");
                break;
            }

            generate_random(array, size);

            f_in = fopen("input.txt", "w");
            if (f_in) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_in, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_in);
            }

            clock_t start = clock();
            long long comparisons = 0;
            int swaps = selection_sort_asc(array, size, &comparisons);
            clock_t stop = clock();

            double time_sec = (double)(stop - start) / CLOCKS_PER_SEC;

            f_out = fopen("output.txt", "w");
            if (f_out) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_out, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_out);
            }

            printf("\nРезультаты:\n");
            printf("Количество сравнений: %lld\n", comparisons);
            printf("Количество перестановок: %d\n", swaps);
            printf("Время работы: %.6f сек\n", time_sec);
            system("pause");
            free(array);
            array = NULL;
            break;
        }

        case '2': {
            system("cls");
            printf("Введите количество элементов массива: ");
            if (scanf("%d", &size) != 1 || size <= 0) {
                printf("Ошибка: неверный размер.\n");
                system("pause");
                break;
            }

            array = (int*)malloc(size * sizeof(int));
            if (!array) {
                printf("Ошибка выделения памяти.\n");
                system("pause");
                break;
            }

            generate_random(array, size);

            f_in = fopen("input.txt", "w");
            if (f_in) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_in, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_in);
            }

            clock_t start = clock();
            long long comparisons = 0;
            int swaps = selection_sort_desc(array, size, &comparisons);
            clock_t stop = clock();

            double time_sec = (double)(stop - start) / CLOCKS_PER_SEC;

            f_out = fopen("output.txt", "w");
            if (f_out) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_out, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_out);
            }

            printf("\nРезультаты (сортировка по убыванию):\n");
            printf("Количество сравнений: %lld\n", comparisons);
            printf("Количество перестановок: %d\n", swaps);
            printf("Время работы: %.6f сек\n", time_sec);
            system("pause");
            free(array);
            array = NULL;
            break;
        }

        case '3': {
            system("cls");
            printf("Введите количество элементов массива: ");
            if (scanf("%d", &size) != 1 || size <= 0) {
                printf("Ошибка: неверный размер.\n");
                system("pause");
                break;
            }

            array = (int*)malloc(size * sizeof(int));
            if (!array) {
                printf("Ошибка выделения памяти.\n");
                system("pause");
                break;
            }

            generate_ascending(array, size);

            f_in = fopen("input.txt", "w");
            if (f_in) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_in, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_in);
            }

            clock_t start = clock();
            long long comparisons = 0;
            int swaps = selection_sort_desc(array, size, &comparisons);
            clock_t stop = clock();

            double time_sec = (double)(stop - start) / CLOCKS_PER_SEC;

            f_out = fopen("output.txt", "w");
            if (f_out) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_out, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_out);
            }

            printf("\nРезультаты (возрастающий -> убывающий):\n");
            printf("Количество сравнений: %lld\n", comparisons);
            printf("Количество перестановок: %d\n", swaps);
            printf("Время работы: %.6f сек\n", time_sec);
            system("pause");
            free(array);
            array = NULL;
            break;
        }

        case '4': {
            system("cls");
            printf("Введите количество элементов массива: ");
            if (scanf("%d", &size) != 1 || size <= 0) {
                printf("Ошибка: неверный размер.\n");
                system("pause");
                break;
            }

            array = (int*)malloc(size * sizeof(int));
            if (!array) {
                printf("Ошибка выделения памяти.\n");
                system("pause");
                break;
            }

            generate_ascending(array, size);

            f_in = fopen("input.txt", "w");
            if (f_in) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_in, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_in);
            }

            clock_t start = clock();
            long long comparisons = 0;
            int swaps = selection_sort_asc(array, size, &comparisons);
            clock_t stop = clock();

            double time_sec = (double)(stop - start) / CLOCKS_PER_SEC;

            f_out = fopen("output.txt", "w");
            if (f_out) {
                for (int i = 0; i < size; ++i)
                    fprintf(f_out, "%d%c", array[i], (i == size - 1) ? '\n' : ' ');
                fclose(f_out);
            }

            printf("\nРезультаты (возрастающий -> возрастающий):\n");
            printf("Количество сравнений: %lld\n", comparisons);
            printf("Количество перестановок: %d\n", swaps);
            printf("Время работы: %.6f сек\n", time_sec);
            system("pause");
            free(array);
            array = NULL;
            break;
        }

        default:
            if (ch == 27) break;
            break;
        }
    } while (ch != 27);

    if (array) free(array);
    return 0;
}
