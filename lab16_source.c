#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>

double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);

int main(void)
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    double *ptr_array;

    int size;
    printf("Введите размер массива > ");
    scanf("%d", &size);

    ptr_array = (double*)malloc(size * sizeof(double));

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

    return 0;
}

double* full_elements(double *ptr_array, int n)
{
    double x = 0;
    for (int i = 0; i < n; i++)
    {
        x += 2.0 / n;
        ptr_array[i] = pow(2.0, x) - 2*x*x - 1;
    }

    return ptr_array;
}

double* calc_elements(double *ptr_array, int n)
{
    double *ptr_out_array = (double*)malloc(n * sizeof(double));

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
        printf("  array[%d] = %f\n", i+1, ptr_array[i]);
    }

    return 0;
}
