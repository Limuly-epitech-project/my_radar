/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include <stdlib.h>
#include <limits.h>
#include "my_radar.h"

static
int split_line(char *line, char *tokens[7])
{
    int count = 0;

    while (*line != '\0') {
        line += my_strspn(line, " \t\n\r");
        if (*line == '\0')
            break;
        if (count >= 7)
            return -1;
        tokens[count] = line;
        count++;
        line += my_strcspn(line, " \t\n\r");
        if (*line != '\0') {
            *(line) = '\0';
            line++;
        }
    }
    return count;
}

static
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

static
int is_in_window(int x, int y)
{
    if (x < 0 || x > 1920 || y < 0 || y > 1080)
        return 0;
    return 1;
}

static
int has_same_delay(handle_struct_t *all, int delay)
{
    for (int i = 0; i < all->nb_plane; i++) {
        if (all->plane[i].delay == delay)
            return 1;
    }
    return 0;
}

int check_script_validity(handle_struct_t *all)
{
    if (all->nb_plane == 0 || all->nb_tower == 0)
        return 84;
    return 0;
}

static void fill_plane_data(handle_struct_t *all, int index, int *vals)
{
    all->plane[index].position_depart.x = vals[0];
    all->plane[index].position_depart.y = vals[1];
    all->plane[index].position_arrival.x = vals[2];
    all->plane[index].position_arrival.y = vals[3];
    all->plane[index].speed = vals[4];
    all->plane[index].delay = vals[5];
    all->plane[index].sprite = NULL;
    all->plane[index].hitbox = NULL;
}

int add_plane(char **tok, handle_struct_t *all)
{
    int vals[6];

    for (int i = 0; i < 6; i++) {
        if (get_uint(tok[i + 1], &vals[i]) == 84)
            return 84;
    }
    if (!is_in_window(vals[0], vals[1]) || !is_in_window(vals[2], vals[3]))
        return 84;
    if (vals[4] == 0 || has_same_delay(all, vals[5]))
        return 84;
    if (create_plane(all) == 84)
        return 84;
    fill_plane_data(all, all->plane_index, vals);
    return 0;
}

int add_tower(char **tok, handle_struct_t *all)
{
    int vals[3];
    int index = 0;

    for (int i = 0; i < 3; i++) {
        if (get_uint(tok[i + 1], &vals[i]) == 84)
            return 84;
    }
    if (!is_in_window(vals[0], vals[1]) || vals[2] == 0)
        return 84;
    if (create_tower(all) == 84)
        return 84;
    index = all->tower_index;
    all->tower[index].position.x = vals[0];
    all->tower[index].position.y = vals[1];
    all->tower[index].radius = vals[2];
    all->tower[index].sprite = NULL;
    all->tower[index].area = NULL;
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
