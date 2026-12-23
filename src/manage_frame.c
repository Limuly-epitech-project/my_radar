/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"

void set_frame_rate(handle_struct_t *all)
{
    sfRenderWindow_setFramerateLimit(all->window, all->max_frame);
}
