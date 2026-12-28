#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int task2(void);

double *full_elements(double *ptr_array, int size);
double *calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);
double *insert(double *ptr_arr, int *size, int index, double num);
int delete_k(double *ptr_arr, int size, int k);

int *full_array(int *ptrarr, int size);
int put_array(int *ptrarr, int size);
void sort_bubble(int *ptrarr, int n);
void sort_cocktail(int *ptrarr, int n);
void sort_select(int *ptrarr, int n);
void sort_inserts(int *ptrarr, int n);

int main(void)
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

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

    double *res_array = calc_elements(ptr_array, size);
    if (res_array == NULL)
    {
        free(ptr_array);
        puts("error");
        return -1;
    }

    printf("Исходный массив:\n");
    put_elements(ptr_array, size);

    printf("Преобразованный массив:\n");
    put_elements(res_array, size);

    free(ptr_array);
    free(res_array);

    return 0;
}

int task2(void)
{
    int size, sort_type;
    clock_t t;
    double elapsed_time;

    printf("Введите размер массива > ");
    scanf("%d", &size);

    int *ptrarr = (int *)malloc(size * sizeof(int));
    if (ptrarr == NULL)
    {
        puts("error");
        return -1;
    }

    full_array(ptrarr, size);

    if (size <= 20)
    {
        printf("Исходный массив:\n");
        put_array(ptrarr, size);
    }

    printf("Выберите сортировку (1 - пузырьковая, 2 - шейкерная, 3 - выбором, 4 - вставками) > ");
    scanf("%d", &sort_type);

    t = clock();
    switch (sort_type)
    {
    case 1:
        sort_bubble(ptrarr, size);
        break;

    case 2:
        sort_kokteil(ptrarr, size);
        break;

    case 3:
        sort_select(ptrarr, size);
        break;

    case 4:
        sort_insert(ptrarr, size);
        break;

    default:
        printf("Неверный выбор\n");
        free(ptrarr);
        return -1;
    }
    elapsed_time = (clock() - t) * 1.0 / CLOCKS_PER_SEC;

    if (size <= 20)
    {
        printf("Отсортированный массив:\n");
        put_array(ptrarr, size);
    }

    printf("Время сортировки: %.6lf сек.\n", elapsed_time);

    free(ptrarr);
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

double *full_elements(double *ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("array[%d] = ", i);
        scanf("%lf", &ptr_array[i]);
    }
    return ptr_array;
}

double *calc_elements(double *ptr_array, int size)
{
    double *new_array = (double *)malloc(size * sizeof(double));
    if (new_array == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < size; i++)
    {
        if ((int)ptr_array[i] % 2 == 0)
        {
            new_array[i] = 1.0;
        }
        else
        {
            new_array[i] = ptr_array[i];
        }
    }
    return new_array;
}

int put_elements(double *ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%.2lf ", ptr_array[i]);
    }
    printf("\n");
    return 0;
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

int *full_array(int *ptrarr, int size)
{
    for (int i = 0; i < size; i++)
    {
        ptrarr[i] = rand() % 1000 - 500;
    }
    return ptrarr;
}

int put_array(int *ptrarr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return 0;
}

void sort_bubble(int *ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

void sort_cocktail(int *ptrarr, int n)
{
    int left = 0;
    int right = n - 1;

    while (left < right)
    {
        for (int j = left; j < right; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                int x = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = x;
            }
        }
        right--;

        for (int j = right; j > left; j--)
        {
            if (ptrarr[j] < ptrarr[j - 1])
            {
                int x = ptrarr[j];
                ptrarr[j] = ptrarr[j - 1];
                ptrarr[j - 1] = x;
            }
        }
        left++;
    }
}

void sort_select(int *ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int imin = i;
        for (int j = i + 1; j < n; j++)
        {
            if (ptrarr[j] < ptrarr[imin])
            {
                imin = j;
            }
        }

        int temp = ptrarr[i];
        ptrarr[i] = ptrarr[imin];
        ptrarr[imin] = temp;
    }
}

void sort_inserts(int *ptrarr, int n)
{
    for (int k = 1; k < n; k++)
    {
        int temp = ptrarr[k];
        int j = k - 1;

        while (j >= 0 && ptrarr[j] > temp)
        {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }

        ptrarr[j + 1] = temp;
    }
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
