#include <stdio.h>
#include <locale.h>
#include <math.h>

void simple_pointers(void);
void l(void);
void d(void);
void byte_output(void);
void home(void);

int main(void)
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    simple_pointers();
    puts("");
    l();
    puts("");
    d();
    puts("");
    byte_output();
    puts("");
    home();

    return 0;
}

void simple_pointers(void)
{
    int *pi, i=5;
    float *pf, f=2.1f;

    printf("%lu\n", sizeof(pi));
    printf("%lu\n", sizeof(pf));

    float PI=3.14159,*p1,*p2;
    p1 = p2 = &PI;

    printf("По адресу p1=%p хранится *p1=%g\n",p1,*p1);
    printf("По адресу p2=%p хранится *p2=%g\n",p2,*p2);
}

void l(void)
{
    _Bool *pa, x = 5;

    pa = &x;
    printf("По адресу %p хранится *ptr=%g\n", pa, *pa);

    pa++;
    printf("По адресу %p хранится *ptr=%g\n", pa, *pa);

    pa--;
    printf("По адресу %p хранится *ptr=%g\n", pa, *pa);
}

void d(void)
{
    float array[10]={1.1, 2.2, 3.3, 4.4};
    float *ptr_a;

    printf("array: %p; %p; %p\n", array, &array[0], &array);

    ptr_a = array;
    printf("%p: %f\n", ptr_a, *ptr_a);

    ptr_a++;
    printf("%p: %f\n", ptr_a, *ptr_a);

    ptr_a += 4;
    printf("%p: %f\n", ptr_a, *ptr_a);

    ptr_a -= 2;
    printf("%p: %f\n", ptr_a, *ptr_a);

    ptr_a = array;
    printf("Проход по массиву через цикл (шаг: 2):\n");
    for (; ptr_a <= &array[9]; ptr_a += 2)
    {
        printf("%p: %f\n", ptr_a, *ptr_a);
    }

    ptr_a = &array[9];
    printf("Обратный проход по массиву через цикл:\n");
    for (; ptr_a >= array; ptr_a--)
    {
        printf("%p: %f\n", ptr_a, *ptr_a);
    }
}

void byte_output(void)
{
    double *ptr, x = 12345.0;
    unsigned char *a;

    ptr = &x;
    a = (unsigned char *)(ptr + 1);

    for (a -= 1; a >= (unsigned char *)ptr; a--)
    {
        printf("%.2x\n", *a);
    }
}

void home(void)
{
    short *ptr;
    unsigned char *a;
    a = (unsigned char *)(ptr + 1);

    int size = 0;
    for (; a > (unsigned char *)ptr; a--)
    {
        size += 1;
    }

    printf("Размер переменной: %d Б", size);
}
