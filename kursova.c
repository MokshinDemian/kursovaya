#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

void vvod(int** A, int n, int t);
int poiskMax(int** A, int n, int t, int* x, int* y);
void stroki(int** A, int t, int x);
void stolbcy(int** A, int n, int y);
void vivod(int** A, int n, int t);
void ochistka(int** A, int n);
void random(int** A, int n, int t);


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
    int x = 0, y = 0;

    puts("Введите размеры массива");
    scanf_s("%d %d", &n, &t);

    // память
    int** A = malloc(n * sizeof(int*));
    if (A == NULL) return 1;
    for (int i = 0; i < n; i++) {
        A[i] = malloc(t * sizeof(int));
        if (A[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(A[k]);
            }
            free(A);
            return 1;
        }
    }
    int ot;
    printf("Выберите способ заполнения фунции:\n");
    printf("1) Рандомный ввод\n");
    printf("2) Ручной ввод\n");
    printf("3) Ввод с файла\n");
    scanf_s("%d", &ot);
    switch(ot){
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
    ochistka(A, n);
    return 0;
}

// ввод
void vvod(int** A, int n, int t) {
    puts("Введите элементы массива");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            scanf_s("%d", &A[i][j]);
        }
    }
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
void stroki(int** A, int t, int x) {
    for (int j = 0; j < t; j++) {
        int temp = A[0][j];
        A[0][j] = A[x][j];
        A[x][j] = temp;
    }
}

//стобцы
void stolbcy(int** A, int n, int y) {
    for (int i = 0; i < n; i++) {
        int temp = A[i][0];
        A[i][0] = A[i][y];
        A[i][y] = temp;
    }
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

// -память
void ochistka(int** A, int n) {
    for (int i = 0; i < n; i++) {
        free(A[i]);
    }
    free(A);
}
// рандом ввод
void random(int** A, int n, int t) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) {
            A[i][j] = rand() % 10 + 1;
        }
    }
}