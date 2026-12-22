/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"
#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <stdbool.h>
#include <math.h>

sfSprite *create_plane_sprite(handle_struct_t *all, int i)
{
    sfSprite *sprite = sfSprite_create(all->plane_texture);
    float dx = all->plane[i].position_arrival.x -
        all->plane[i].position_depart.x;
    float dy = all->plane[i].position_arrival.y -
        all->plane[i].position_depart.y;
    float angle = atan2f(dy, dx) * (180 / 3.14159265f);

    if (!sprite)
        return NULL;
    sfSprite_setTexture(sprite, all->plane_texture, true);
    sfSprite_setPosition(sprite, all->plane[i].position_depart);
    sfSprite_setRotation(sprite, angle);
    return sprite;
}

void init_planes(handle_struct_t *all)
{
    all->total = all->nb_plane;
    all->plane_texture = sfTexture_createFromFile("assets/plane.png", NULL);
    if (!all->plane_texture)
        return;
    for (int i = 0; i < all->total; i++)
        all->plane[i].sprite = create_plane_sprite(all, i);
}

int is_intersecting_planes(sfSprite *s1, sfSprite *s2)
{
    sfVector2f pos1 = sfSprite_getPosition(s1);
    sfVector2f pos2 = sfSprite_getPosition(s2);
    float dx = (pos1.x - 10) - (pos2.x - 10);
    float dy = (pos1.y - 10) - (pos2.y - 10);
    float min_dist = 20.0f;

    if (dx * dx + dy * dy <= min_dist * min_dist)
        return 1;
    return 0;
}

static
void destroy_colide(handle_struct_t *all, int i, int j)
{
    sfSprite_destroy(all->plane[i].sprite);
    sfSprite_destroy(all->plane[j].sprite);
    all->plane[i].sprite = NULL;
    all->plane[j].sprite = NULL;
}

static
void check_plane_collision(handle_struct_t *all, int i)
{
    for (int j = i + 1; j < all->total; j++) {
        if (!all->plane[j].sprite)
            continue;
        if (is_intersecting_planes(all->plane[i].sprite,
            all->plane[j].sprite)) {
            destroy_colide(all, i, j);
            break;
        }
    }
}

void draw_planes(handle_struct_t *all)
{
    for (int i = 0; i < all->total; i++) {
        if (all->plane[i].sprite)
            check_plane_collision(all, i);
        if (all->plane[i].sprite)
            sfRenderWindow_drawSprite(all->window,
                all->plane[i].sprite, NULL);
    }
}

void destroy_planes(handle_struct_t *all)
{
    for (int i = 0; i < all->total; i++) {
        if (all->plane[i].sprite) {
            sfSprite_destroy(all->plane[i].sprite);
            all->plane[i].sprite = NULL;
        }
    }
    if (all->plane_texture)
        sfTexture_destroy(all->plane_texture);
}
