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


int create_window(handle_struct_t *all)
{
    const sfVideoMode mode = {{1920, 1080}, 32};

    all->window = sfRenderWindow_create(mode,
        "my_radar", sfResize | sfClose, sfWindowed, NULL);
    if (all->window == NULL)
        return 84;
    return 0;
}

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
    sfVector2f position1 = sfCircleShape_getPosition(c1);
    sfVector2f position2 = sfCircleShape_getPosition(c2);
    int rad1 = sfCircleShape_getRadius(c1);
    int rad2 = sfCircleShape_getRadius(c2);
    int a = position1.x + rad1;
    int b = position1.y + rad1;
    int a2 = position2.x + rad2;
    int b2 = position2.y + rad2;

    if (((a * a) - (2 * a * a2) + (a2 * a2))
        + ((b * b) - (2 * b * b2) + (b2 * b2))
        <= ((rad1 * rad1) + (2 * rad1 * rad2) + (rad2 * rad2))) {
        sfCircleShape_setFillColor(c1, sfRed);
        sfCircleShape_setFillColor(c2, sfWhite);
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

    all->total = 500;
    circles = malloc(sizeof(sfCircleShape *) * all->total);
    if (!circles)
        return;
    srand(time(NULL));
    for (int i = 0; i < all->total; i++) {
        pos = (sfVector2f){rand() % 1920, rand() % 1080};
        radius = 10 + (rand() % 50);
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
void render(handle_struct_t *all)
{
    sfEvent event = {0};

    create_circles(all);
    while (sfRenderWindow_isOpen(all->window)) {
        analyse_events(all, event);
        sfRenderWindow_clear(all->window, sfBlack);
        draw_circle(all);
        sfRenderWindow_display(all->window);
    }
    for (int i = 0; i < all->total; i++) {
        sfCircleShape_destroy(all->circles[i]);
    }
    free(all->circles);
}

static
void my_radar(handle_struct_t *all)
{
    create_window(all);
    render(all);
    sfRenderWindow_destroy(all->window);
}

int main(void)
{
    handle_struct_t all;

    my_radar(&all);
}
