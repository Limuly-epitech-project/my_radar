/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include <stdlib.h>
#include "my_radar.h"

int create_tower(handle_struct_t *all)
{
    struct tower_s *new_arr = NULL;

    new_arr = malloc(sizeof(struct tower_s) * (all->nb_tower + 1));
    if (!new_arr)
        return 84;
    for (int i = 0; i < all->nb_tower; i++)
        new_arr[i] = all->tower[i];
    free(all->tower);
    all->tower = new_arr;
    all->tower_index = all->nb_tower;
    all->nb_tower++;
    return 0;
}

int create_plane(handle_struct_t *all)
{
    struct plane_s *new_arr = NULL;

    new_arr = malloc(sizeof(struct plane_s) * (all->nb_plane + 1));
    if (!new_arr)
        return 84;
    for (int i = 0; i < all->nb_plane; i++)
        new_arr[i] = all->plane[i];
    free(all->plane);
    all->plane = new_arr;
    all->plane_index = all->nb_plane;
    all->nb_plane++;
    return 0;
}
