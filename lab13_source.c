#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

int main(void)
{
    setlocale(LC_CTYPE, "RUS.UTF-8");

    char name[50];
    char greeting[60];

    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);

    for (int i = 0; name[i] != '\0'; i++)
    {
        name[i] = toupper(name[i]);
    }

    size_t len = strlen(name);
    if (len > 0)
    {
        name[len + 1] = '\0';
        name[len] = name[len - 1];
        name[len - 1] = '_';
    }

    strcpy(greeting, "Привет, ");
    strcat(greeting, name);

    for (int i = (int)strlen(greeting); i < 40; i++)
    {
        printf("%d", i);
        strcat(greeting, "!");
    }

    puts(greeting);

    return 0;
}
