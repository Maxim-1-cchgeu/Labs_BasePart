#include <stdio.h>
#include <locale.h>
#include <math.h>

#define MATRIX_SIZE 7

void full_matrix(int *matrix);
void transpose_matrix(int *matrix, int *transposed_matrix);
void print_matrix(int *matrix);
int count_elements(int *matrix);
int count_pairs(int *matrix);
void find_max(int *matrix);

void home();

int main()
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    home();
    int rows;
    printf("Введите количество строк > ");
    scanf("%d", &rows);

    int columns;
    printf("Введите количество столбцов > ");
    scanf("%d", &columns);

    double array[rows][columns];

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            array[i][j] = (double)(j + 1) / (i + 1);
        }
    }


    printf("    / ");
    for (int j = 0; j < columns; j++)
    {
        printf("%5d ", j);
    }
    printf("\n");

    for (int i = 0; i < rows; i++)
    {
        printf("%5d ", i);
        for (int j = 0; j < columns; j++)
        {
            printf("%5.3f ", array[i][j]);
        }
        printf("\n");
    }
    
    printf("Левый верхний угол: %f\n", array[0][0]);

    int search_row;
    printf("Введите номер строки для поиска минимального элемента > ");
    scanf("%d", &search_row);

    double min_element = array[search_row+1][0];
    for (int j = 1; j < columns; j++)
    {
        if (array[search_row+1][j] < min_element)
            min_element = array[search_row+1][j];
    }
    printf("Минимальный элемент в строке: %f\n", min_element);
    







    int matrix[MATRIX_SIZE][MATRIX_SIZE];
    full_matrix(*matrix);
    printf("Матрица:\n");
    print_matrix(*matrix);
    printf("\n");

    int transposed_matrix[MATRIX_SIZE][MATRIX_SIZE];
    transpose_matrix(*matrix, *transposed_matrix);
    printf("Транспонированная матрица:\n");
    print_matrix(*transposed_matrix);
    printf("\n");

    printf("Количество элементов второго столбца массива, меньших -5: %d\n", count_elements(*transposed_matrix));
    printf("Число пар одинаковых соседних элементов: %d\n", count_pairs(*transposed_matrix));
    find_max(*transposed_matrix);


    return 0;
}

void full_matrix(int *matrix)
{
    int number = -10;

    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            *(matrix + i * MATRIX_SIZE + j) = number;
            if (number == 10) 
                number = -10;
            else 
                number++;
        }
    }
}

void transpose_matrix(int *matrix, int *transposed_matrix)
{
    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            *(transposed_matrix + i * MATRIX_SIZE + j) = *(matrix + j * MATRIX_SIZE + i);
        }
    }
}

void print_matrix(int *matrix)
{
    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            printf("%3d ", *(matrix + i * MATRIX_SIZE + j));
        }
        printf("\n");
    }
}

int count_elements(int *matrix)
{
    int count;
    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        if (*(matrix + i * MATRIX_SIZE + 1) < -5)
        {
            count++;
        }
    }

    return count;
}

int count_pairs(int *matrix)
{
    int pairs_count;
    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            if (j + 1 < MATRIX_SIZE && *(matrix + i * MATRIX_SIZE + j) == *(matrix + i * MATRIX_SIZE + j + 1))
            {
                pairs_count++;
            }

            if (i + 1 < MATRIX_SIZE && *(matrix + i * MATRIX_SIZE + j) == *(matrix + (i + 1) * MATRIX_SIZE + j))
            {
                pairs_count++;
            }
        }
    }

    return pairs_count;
}

void find_max(int *matrix)
{
    int max;
    int max_r, max_c;
    for (int i = 0; i < MATRIX_SIZE; i++)
    {
        for (int j = 0; j < MATRIX_SIZE; j++)
        {
            if (*(matrix + i * MATRIX_SIZE + j) >= max)
            {
                max = *(matrix + i * MATRIX_SIZE + j);
                max_r = i;
                max_c = j;
            }
        }
    }

    printf("Самый нижний максимальный элемент находится в (%d; %d)\n", max_r + 1, max_c + 1);
}


#define ROWS 25
#define SEATS 36
#define CHECKED_ROW 12
void home()
{
    int hall[ROWS][SEATS] = { [CHECKED_ROW - 1] = {0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0} };

    int sold_tickets = 0;
    for (int j = 0; j < SEATS; j++)
    {
        if (hall[CHECKED_ROW - 1][j] == 1)
            sold_tickets++;
    }

    printf("Число проданных билетов на места в 12-м ряду: %d\n", sold_tickets);
}
