#include <stdio.h>
#include <locale.h>
#include <math.h>

#define N 50

double* full_elements(double *ptr_array, int n);
int put_elements(double *ptr_array, int n);
double* calc_elements(double *ptr_array, int n);
double sum_elements(double *ptr_array, int begin, int end);
int find_element(double *ptr_array, int n, double element);
double find_max(double *ptr_array, int n, int k);

int main()
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    double array[N];

    int size;
    printf("Введите размер массива > ");
    scanf("%d", &size);

    full_elements(array, size);
    put_elements(array, size);

    calc_elements(array, size);
    put_elements(array, size);

    sum_elements(array, 0, size-1);
    put_elements(array, size);

    find_element(array, size, 3.0);
    put_elements(array, size);

    find_max(array, size, size-1);
    put_elements(array, size);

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

int put_elements(double *ptr_array, int n)
{
    printf("Элементы массива");
    for (int i = 0; i < n; i++)
    {
        printf("array[%d] = %f", i+1, ptr_array[i]);
    }

    return 0;
}

double* calc_elements(double *ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        ptr_array[i] *= ptr_array[i];
    }

    return ptr_array;
}

double sum_elements(double *ptr_array, int begin, int end)
{
    double sum = 0;

    for (int i = begin; i <= end; i++)
    {
        sum += ptr_array[i];
    }

    return sum;
}

int find_element(double *ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
    {
        if (ptr_array[i] == element)
        {
            return i;
        }
    }
       
    return -1;
}

double find_max(double *ptr_array, int n, int k)
{
    if (k > n) k = n;

    double max = ptr_array[0];
    
    for (int i = 1; i <= k; i++)
    {
        if (ptr_array[i] > max)
        {
            max = ptr_array[i];
        }
    }

    return max;
}
