#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
//функции ввода
int** vvodfile(int** A, int n, int t);
int** vvod(int** A, int n, int t);
void** random(int** A, int n, int t);
//выражения
int poiskMax(int** A, int n, int t, int* x, int* y);
int** stroki(int** A, int t, int x);
int** stolbcy(int** A, int n, int y);
//вывод
void vivod(int** A, int n, int t);



int main(void) {
    setlocale(LC_ALL, ".UTF8");
    srand(time(NULL));
    printf("*************************************************\n");
    printf("*            Курсовой проект                    *\n");
    printf("*   Дисциплина: Основы програмирования          *\n");
    printf("*         Тема: Обработка матрицы               *\n");
    printf("*   Выполнил: Мокшин Демьян Дмитриевич,бОТИ-262 *\n");
    printf("*************************************************\n");
    printf("\n Задача: Найти максимальный элемант матрицы и переставить строки и столбцы так, чтобы он показался в левом вехнем углу\n");
    int n, t, max;
    int x = 0, y = 0, pov;
    do {
        puts("Введите размеры массива(n,t):");
        scanf_s("%d %d", &n, &t);
        if ( n <= 0 || t <= 0) {
             printf("Неверные размеры массива\n");
             return 1;
        }

        // память
        int** A = malloc(n * sizeof(int*));
        if (A == NULL) {
            printf("Ошибка выделения памяти\n");
            return 1;
        }
        for (int i = 0; i < n; i++) {
            A[i] = malloc(t * sizeof(int));
            if (A[i] == NULL) {
                printf("Ошибка выделения памяти\n");
            }
        }
        int ot;
        printf("Выберите способ заполнения фунции:\n");
        printf("1) Рандомный ввод\n");
        printf("2) Ручной ввод\n");
        printf("3) Ввод с файла\n");
        scanf_s("%d", &ot);
        switch (ot) {
        case 1:
            printf("Рандомный ввод\n");
            random(A, n, t);
            puts("Было:");
            vivod(A, n, t);
            break;
        case 2:
            printf("Ручной ввод\n");
            vvod(A, n, t);
            break;
        case 3:
            printf("Ввод из файла\n");
            vvodfile(A, n, t);
            break;
        default:
            printf("Неверный ввод\n");
            break;
        }



        max = poiskMax(A, n, t, &x, &y);
        stroki(A, t, x);
        stolbcy(A, n, y);
        puts("Результат:");
        vivod(A, n, t);
        for (int i = 0; i < n; i++) {
            free(A[i]);
        }
        free(A);
        printf("\n Повторить программу?(1 - Да, 0 - Нет)\n");
        scanf_s("%d", &pov);
    } while (pov == 1);
    return 0;
}



// ввод
int **vvod(int** A, int n, int t) {
    puts("Введите элементы массива");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            scanf_s("%d", &A[i][j]);
        }
    }
    return A;
}

// макс
int poiskMax(int** A, int n, int t, int* x, int* y) {
    int max = A[0][0];
    *x = 0;
    *y = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            if (A[i][j] > max) {
                max = A[i][j];
                *x = i;
                *y = j;
            }
        }
    }
    return max;
}

//строчки 
int** stroki(int** A, int t, int x) {
    for (int j = 0; j < t; j++) {
        int temp = A[0][j];
        A[0][j] = A[x][j];
        A[x][j] = temp;
    }
    return A;
}

//стобцы
int** stolbcy(int** A, int n, int y) {
    for (int i = 0; i < n; i++) {
        int temp = A[i][0];
        A[i][0] = A[i][y];
        A[i][y] = temp;
    }
    return A;
}

//вывод
void vivod(int** A, int n, int t) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            printf("%4d", A[i][j]);
        }
        printf("\n");
    }
}


// рандом ввод
void **random(int** A, int n, int t) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            A[i][j] = rand() % 10 + 1;
        }
    }
    return A;
}

//ввод из файла
int** vvodfile(int** A, int n, int t) {
    FILE* file = fopen("matrix.txt", "r");
    if (file == NULL) {
        printf("Ошибка открытия matrix.txt\n");
        return A;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            if (fscanf_s(file, "%d", &A[i][j]) != 1) {
                A[i][j] = 0;
            }
        }
    }
    fclose(file);
    return A;
}