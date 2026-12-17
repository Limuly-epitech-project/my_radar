/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

int is_allow(char c, char *accept)
{
    int i = 0;

    while (accept[i] != '\0') {
        if (accept[i] == c)
            return 1;
        i++;
    }
    return 0;
}

int my_strspn(char *s, char *accept)
{
    int i = 0;

    while (s[i] != '\0' && is_allow(s[i], accept)) {
        i++;
    }
    return i;
}
