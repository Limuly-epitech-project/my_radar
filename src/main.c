/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"

int main(int argc, char **argv)
{
    handle_struct_t all = {0};

    all.max_frame = 30;
    if (argc == 2 && my_strcmp(argv[1], "-h") == 0)
        return print_usage("usage.txt", 0);
    if (argc != 2)
        return 84;
    if (open_file(argv[1], &all) == 84)
        return 84;
    my_radar(&all);
}
