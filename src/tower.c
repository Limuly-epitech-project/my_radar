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

static
sfCircleShape *create_tower_area(handle_struct_t *all, int i)
{
    sfCircleShape *circle = sfCircleShape_create();
    float r = all->tower[i].radius;
    sfVector2f pos = {
        all->tower[i].position.x - r,
        all->tower[i].position.y - r
    };
    sfColor transparent = {0, 0, 0, 0};

    if (!circle)
        return NULL;
    sfCircleShape_setRadius(circle, r);
    sfCircleShape_setFillColor(circle, transparent);
    sfCircleShape_setOutlineColor(circle, sfBlue);
    sfCircleShape_setOutlineThickness(circle, 2.0f);
    sfCircleShape_setPosition(circle, pos);
    return circle;
}

static
sfRectangleShape *create_tower_rect(handle_struct_t *all, int i)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    float size = 30.0f;
    sfVector2f rect_size = {size, size};
    sfVector2f pos = {
        all->tower[i].position.x - (size / 2.0f),
        all->tower[i].position.y - (size / 2.0f)
    };

    if (!rect)
        return NULL;
    sfRectangleShape_setSize(rect, rect_size);
    sfRectangleShape_setTexture(rect, all->tower_texture, true);
    sfRectangleShape_setPosition(rect, pos);
    return rect;
}

void init_towers(handle_struct_t *all)
{
    all->tower_texture = sfTexture_createFromFile("assets/tower.png", NULL);
    if (!all->tower_texture)
        return;
    for (int i = 0; i < all->nb_tower; i++) {
        all->tower[i].sprite = create_tower_rect(all, i);
        all->tower[i].area = create_tower_area(all, i);
    }
}

int is_plane_in_tower(handle_struct_t *all, sfVector2f *plane_pos)
{
    float dx;
    float dy;
    float r;

    for (int i = 0; i < all->nb_tower; i++) {
        dx = plane_pos->x - all->tower[i].position.x;
        dy = plane_pos->y - all->tower[i].position.y;
        r = all->tower[i].radius;
        if (dx * dx + dy * dy <= r * r)
            return 1;
    }
    return 0;
}

void draw_towers(handle_struct_t *all)
{
    for (int i = 0; i < all->nb_tower; i++) {
        if (all->show_sprites && all->tower[i].sprite)
            sfRenderWindow_drawRectangleShape(all->window,
                all->tower[i].sprite, NULL);
        if (all->show_hitboxes && all->tower[i].area)
            sfRenderWindow_drawCircleShape(all->window,
                all->tower[i].area, NULL);
    }
}

void destroy_towers(handle_struct_t *all)
{
    for (int i = 0; i < all->nb_tower; i++) {
        if (all->tower[i].sprite) {
            sfRectangleShape_destroy(all->tower[i].sprite);
            all->tower[i].sprite = NULL;
        }
        if (all->tower[i].area) {
            sfCircleShape_destroy(all->tower[i].area);
            all->tower[i].area = NULL;
        }
    }
    if (all->tower_texture)
        sfTexture_destroy(all->tower_texture);
}
