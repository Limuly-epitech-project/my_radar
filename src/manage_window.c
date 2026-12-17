/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"

int create_window(handle_struct_t *all)
{
    const sfVideoMode mode = {{1920, 1080}, 32};

    all->window = sfRenderWindow_create(mode,
        "my_radar", sfResize | sfClose, sfWindowed, NULL);
    if (all->window == NULL)
        return 84;
    return 0;
}
