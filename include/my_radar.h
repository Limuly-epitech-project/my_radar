/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#ifndef MY_RADAR_H
    #define MY_RADAR_H

    #include <CSFML/Graphics.h>

typedef struct handle_struct_s {
    sfRenderWindow *window;
    sfClock *clock;
    sfCircleShape **circles;
    int total;
}handle_struct_t;

#endif
