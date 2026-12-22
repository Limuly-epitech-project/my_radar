/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"
#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

void analyse_events(handle_struct_t *all, sfEvent event)
{
    while (sfRenderWindow_pollEvent(all->window, &event)){
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(all->window);
    }
}

static
sfCircleShape *create_circle(sfVector2f *position, float radius)
{
    int thickness = 1;
    sfCircleShape *rond = sfCircleShape_create();

    sfCircleShape_setPosition(rond, *position);
    sfCircleShape_setRadius(rond, radius);
    sfCircleShape_setFillColor(rond, sfTransparent);
    sfCircleShape_setOutlineColor(rond, sfWhite);
    sfCircleShape_setOutlineThickness(rond, thickness);
    return (rond);
}

static
int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2)
{
    sfVector2f pos1 = sfCircleShape_getPosition(c1);
    sfVector2f pos2 = sfCircleShape_getPosition(c2);
    float rad1 = sfCircleShape_getRadius(c1);
    float rad2 = sfCircleShape_getRadius(c2);
    float dx = (pos1.x + rad1) - (pos2.x + rad2);
    float dy = (pos1.y + rad1) - (pos2.y + rad2);
    float sum_rad = rad1 + rad2;

    if (dx * dx + dy * dy <= sum_rad * sum_rad) {
        sfCircleShape_setFillColor(c1, sfRed);
        sfCircleShape_setFillColor(c2, sfRed);
        return 1;
    }
    return 0;
}

static
void create_circles(handle_struct_t *all)
{
    sfVector2f pos;
    sfCircleShape **circles = NULL;
    float radius;

    all->total = all->plane_index;
    printf("%d\n", all->plane_index);
    circles = malloc(sizeof(sfCircleShape *) * all->total);
    if (!circles)
        return;
    for (int i = 0; i < all->total; i++) {
        pos = (sfVector2f){all->plane[i].position_depart.x, all->plane[i].position_depart.y};
        radius = 20;
        circles[i] = create_circle(&pos, radius);
    }
    all->circles = circles;
}

static
void draw_circle(handle_struct_t *all)
{
    for (int i = 0; i < all->total; i++) {
        for (int j = i + 1; j < all->total; j++) {
            is_intersecting_circles(all->circles[i], all->circles[j]);
        }
        sfRenderWindow_drawCircleShape(all->window, all->circles[i], NULL);
    }
}

static
void mover_update(handle_struct_t *all, float dt)
{
    float dx = 0;
    float dy = 0;
    float dist = 0;
    float step = 0;

    for (int i = 0; i < all->total; i++) {
        step = all->plane[i].speed * dt;
        dx = all->plane[i].position_arrival.x - all->plane[i].position_depart.x;
        dy = all->plane[i].position_arrival.y - all->plane[i].position_depart.y;
        dist = sqrtf(dx * dx + dy * dy);
        if (dist <= step || dist == 0.0f) {
            all->plane[i].position_depart = all->plane[i].position_arrival;
            continue;
        }
        all->plane[i].position_depart.x += (dx / dist) * step;
        all->plane[i].position_depart.y += (dy / dist) * step;
    }
}

void render(handle_struct_t *all)
{
    sfEvent event = {0};
    float dt = 0;

    init_planes(all);
    sfClock_restart(all->clock);
    while (sfRenderWindow_isOpen(all->window)) {
        analyse_events(all, event);
        dt = sfTime_asSeconds(sfClock_restart(all->clock));
        mover_update(all, dt);
    for (int i = 0; i < all->total; i++) {
        if (all->plane[i].sprite != NULL) {
            sfSprite_setPosition(all->plane[i].sprite,
                all->plane[i].position_depart);
        }
    }
        sfRenderWindow_clear(all->window, sfBlack);
        draw_planes(all);
        sfRenderWindow_display(all->window);
    }
    destroy_planes(all);
}

void my_radar(handle_struct_t *all)
{
    create_window(all);
    create_clock(all);
    set_frame_rate(all);
    render(all);
    sfRenderWindow_destroy(all->window);
}
