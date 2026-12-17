/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

int compare(char c, char *reject)
{
    for (int i = 0; reject[i] != '\0'; i++) {
        if (c == reject[i]) {
            return 1;
        }
    }
    return 0;
}

int my_strcspn(char *source, char *reject)
{
    int count = 0;

    while (source[count] != '\0') {
        if (compare(source[count], reject)) {
            return count;
        }
        count++;
    }
    return count;
}
