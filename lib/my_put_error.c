/*
** EPITECH PROJECT, 2026
** tesst
** File description:
** test
*/

#include <unistd.h>

static
void my_putchar_err(char c)
{
    write(2, &c, 1);
}

int my_put_error(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        my_putchar_err(str[i]);
    }
    return (0);
}
