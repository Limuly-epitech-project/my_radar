/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#ifndef MY_RADAR_H
    #define MY_RADAR_H

    #include <CSFML/Graphics.h>
    #include <stdio.h>

typedef struct aircraft_s {
    sfSprite *sprite;
    sfVector2f position_depart;
    sfVector2f position_arrival;
    int speed;
    int delay;
    int number;
}aircraft_t;

typedef struct tower_s {
    sfSprite *sprite;
    sfVector2f position;
    int area;
    int number;
}tower_t;

typedef struct handle_struct_s {
    aircraft_t *aircraft;
    tower_t *tower;
    sfRenderWindow *window;
    sfClock *clock;
    unsigned int max_frame;
    sfCircleShape **circles;
    int total;
    int nb_aircraft;
    int aircraft_index;
}handle_struct_t;

int my_strcspn(char *source, char *reject);
int my_strspn(char *s, char *accept);
int my_getnbr(char const *str);

int parse_line(char *line, handle_struct_t *all);
void my_radar(handle_struct_t *all);
int open_file(char *filepath, handle_struct_t *all);

int create_window(handle_struct_t *all);
void create_clock(handle_struct_t *all);
void set_frame_rate(handle_struct_t *all);

#endif
