/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include <stdlib.h>
#include <limits.h>
#include "my_radar.h"

static int split_line(char *line, char *tokens[7])
{
    int count = 0;

    while (*line != '\0') {
        line += my_strspn(line, " \t\n\r");
        if (*line == '\0')
            break;
        if (count >= 7)
            return -1;
        tokens[count++] = line;
        line += my_strcspn(line, " \t\n\r");
        if (*line != '\0')
            *(line++) = '\0';
    }
    return count;
}

int get_uint(const char *str, int *val)
{
    long res = 0;

    if (str == NULL || str[0] == '\0')
        return 84;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 84;
        res = res * 10 + (str[i] - '0');
        if (res > INT_MAX)
            return 84;
    }
    *val = (int)res;
    return 0;
}

int create_plane(handle_struct_t *all)
{
    if (all->nb_aircraft <= 0)
        return 0;
    all->aircraft = malloc(sizeof(struct aircraft_s) * all->nb_aircraft);
    if (!all->aircraft)
        return 84;
    for (int i = 0; i < all->nb_aircraft; i++) {
        all->aircraft[i].position_depart.x = 0;
        all->aircraft[i].position_depart.y = 0;
        all->aircraft[i].position_arrival.x = 0;
        all->aircraft[i].position_arrival.y = 0;
        all->aircraft[i].speed = 0;
        all->aircraft[i].delay = 0;
        all->aircraft[i].sprite = NULL;
    }
    all->aircraft_idx = 0;
    return 0;
}

int add_plane(char **tok, handle_struct_t *all)
{
    int idx = all->aircraft_idx;
    int vals[6];

    if (idx >= all->nb_aircraft)
        return 84;
    for (int i = 0; i < 6; i++) {
        if (get_uint(tok[i + 1], &vals[i]) == 84)
            return 84;
    }
    if (vals[4] == 0)
        return 84;
    all->aircraft[idx].position_depart.x = vals[0];
    all->aircraft[idx].position_depart.y = vals[1];
    all->aircraft[idx].position_arrival.x = vals[2];
    all->aircraft[idx].position_arrival.y = vals[3];
    all->aircraft[idx].speed = vals[4];
    all->aircraft[idx].delay = vals[5];
    all->aircraft_idx++;
    return 0;
}

int add_tower(char **tok, handle_struct_t *all)
{
    int vals[3];

    (void)all;
    for (int i = 0; i < 3; i++) {
        if (get_uint(tok[i + 1], &vals[i]) == 84)
            return 84;
    }
    return 0;
}

int parse_line(char *line, handle_struct_t *all)
{
    char *tok[7];
    int nb = split_line(line, tok);

    if (nb == 0)
        return 0;
    if (nb == 7 && tok[0][0] == 'A' && tok[0][1] == '\0')
        return add_plane(tok, all);
    if (nb == 4 && tok[0][0] == 'T' && tok[0][1] == '\0')
        return add_tower(tok, all);
    return 84;
}
