/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include <fcntl.h>
#include <unistd.h>
#include "my_radar.h"

int print_usage(char const *path, bool err)
{
    int fd = open(path, O_RDONLY);
    char buffer[33];
    int size = 0;

    if (fd == -1)
        return 84;
    size = read(fd, buffer, 32);
    while (size > 0) {
        buffer[size] = '\0';
        if (err == true) {
            my_putstr(buffer);
        } else {
            my_put_error(buffer);
        }
        size = read(fd, buffer, 32);
    }
    close(fd);
    return 0;
}
