#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

int task1(void);
int task2(void);
double *full_elements(double *ptr_array, int size);
double *calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);
double *insert(double *ptr_arr, int *size, int index, double num);
int delete_k(double *ptr_arr, int size, int k);

int main(void)
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    task1();
    printf("\n");
    task2();

    return 0;
}

int task1(void)
{
    double *ptr_array;

    int size;
    printf("Введите размер массива > ");
    scanf("%d", &size);

    ptr_array = (double *)malloc(size * sizeof(double));

    if (ptr_array == NULL)
    {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);
    double *ptr_calc_array = calc_elements(ptr_array, size);

    if (ptr_calc_array == NULL)
    {
        puts("error");
        return -1;
    }

    put_elements(ptr_array, size);
    printf("\n");
    put_elements(ptr_calc_array, size);

    free(ptr_calc_array);
    free(ptr_array);
}

double *full_elements(double *ptr_array, int n)
{
    double x = 0;
    for (int i = 0; i < n; i++)
    {
        x += 2.0 / n;
        ptr_array[i] = pow(2.0, x) - 2 * x * x - 1;
    }

    return ptr_array;
}

double *calc_elements(double *ptr_array, int n)
{
    double *ptr_out_array = (double *)malloc(n * sizeof(double));

    if (ptr_out_array == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
    {
        ptr_out_array[i] = ptr_array[i] * ptr_array[i];
    }

    return ptr_out_array;
}

int put_elements(double *ptr_array, int n)
{
    printf("Элементы массива:\n");
    for (int i = 0; i < n; i++)
    {
        printf("  array[%d] = %f\n", i + 1, ptr_array[i]);
    }

    return 0;
}

int task2(void)
{
    double *ptr_array;
    int size, a;

    printf("Введите размер массива > ");
    scanf("%d", &size);

    ptr_array = (double *)malloc(size * sizeof(double));
    if (ptr_array == NULL)
    {
        puts("error");
        return -1;
    }

    for (int i = 0; i < size; i++)
    {
        ptr_array[i] = (double)rand() / RAND_MAX * 2.0 - 1.0;
    }

    printf("Исходный массив:\n");
    put_elements(ptr_array, size);

    printf("Введите значение A. Все элементы, превышающие это значение удалятся > ", size - 1);
    scanf("%d", &a);

    for (int i = 0; i < size; i++)
    {
        if (ptr_array[i] > a)
        {
            size = delete_k(ptr_array, size, i);
        }
    }

    printf("После удаления:\n");
    put_elements(ptr_array, size);

    double last_negative = 0;
    int last_negative_idx = 0;
    for (int i = 0; i < size; i++)
    {
        if (last_negative > ptr_array[i])
        {
            last_negative = ptr_array[i];
            last_negative_idx = i;
        }
    }
    ptr_array = insert(ptr_array, &size, last_negative_idx, -999.0);
    printf("После вставки -999 после последнего отрицательного элемента:\n");
    put_elements(ptr_array, size);

    free(ptr_array);
    return 0;
}

double *insert(double *ptr_arr, int *size, int index, double num)
{
    int size_n = (*size) + 1;
    if (ptr_arr == NULL)
        return NULL;
    
    double *ptr_arr_n = (double *)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL)
        return ptr_arr;
    
    ptr_arr = ptr_arr_n;
    for (int i = size_n - 1; i > index; i--)
    {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    
    ptr_arr[index] = num;
    *size = size_n;
    
    return ptr_arr;
}

int delete_k(double *ptr_arr, int size, int k)
{
    int n = size - 1;
    for (int i = k; i < (size - 1); i++)
    {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}
