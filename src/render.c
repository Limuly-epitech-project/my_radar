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
    if (event.type == sfEvtKeyPressed) {
        if (event.key.code == sfKeyL)
            all->show_hitboxes = !all->show_hitboxes;
        if (event.key.code == sfKeyS)
            all->show_sprites = !all->show_sprites;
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

    init_towers(all);
    init_planes(all);
    sfClock_restart(all->clock);
    while (sfRenderWindow_isOpen(all->window)) {
        analyse_events(all, event);
        dt = sfTime_asSeconds(sfClock_restart(all->clock));
        mover_update(all, dt);
        sfRenderWindow_clear(all->window, sfBlack);
        draw_towers(all);
        draw_planes(all);
        sfRenderWindow_display(all->window);
        if (all_planes_done(all))
            sfRenderWindow_close(all->window);
    }
    destroy_planes(all);
    destroy_towers(all);
}

void my_radar(handle_struct_t *all)
{
    create_window(all);
    create_clock(all);
    set_frame_rate(all);
    render(all);
    sfClock_destroy(all->clock);
    sfRenderWindow_destroy(all->window);
}
