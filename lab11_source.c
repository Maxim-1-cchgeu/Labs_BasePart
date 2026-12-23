#include <stdio.h>
#include <locale.h>

#define N 10
#define FUNCTION_START 2.0
#define FUNCTION_END 4.0

void simple_array();
void tabulation();
double fun_calc(int i);

int main()
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    simple_array();
    puts("");
    tabulation();
    puts("");
    home();

    return 0;
}

void simple_array()
{
    float A[N];

    float temp;
    for (int i = 0; i < N; i++)
    {
        printf("a[%d] = ", i + 1);
        scanf("%f", &temp);
        A[i] = temp;
    }

    float quad_A[N];
    float sum = 0.0f;

    for (int i = 0; i < N; i++)
    {
        quad_A[i] = A[i] * A[i];
        printf("| %d | %f | %f\n", i, A[i], quad_A[i]);
        sum += A[i];
    }

    printf("Среднее арифметическое: %f\n", sum / N);
}

void tabulation()
{
    double values[100];
    double sum_positive = 0;
    double sum_negative = 0;
    int count_positive = 0;
    int count_negative = 0;

    for (int i = 0; i < 100; i++)
    {
        values[i] = fun_calc(i);
        if (values[i] > 0.0)
        {
            sum_positive += values[i];
            count_positive += 1;
        }
        else
        {
            sum_negative += values[i];
            count_negative += 1;
        }
    }

    printf("values: %.2f & %-.2f; %d & %d; %.3f\n", sum_positive, sum_negative, count_positive, count_negative, sum_positive / 100);
}

double fun_calc(int i)
{
    return FUNCTION_START + (FUNCTION_END - FUNCTION_START) / 100 * i;
}
