/*
** EPITECH PROJECT, 2026
** test
** File description:
** test
*/

#include "my_radar.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static
bool is_line_empty(const char *line)
{
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
            return false;
    }
    return true;
}

static
int read_file_content(FILE *file, handle_struct_t *all)
{
    char *line = NULL;
    size_t len = 0;
    bool has_content = false;

    while (getline(&line, &len, file) != -1) {
        if (is_line_empty(line) || parse_line(line, all) == 84) {
            free(line);
            return 84;
        }
        has_content = true;
    }
    free(line);
    if (!has_content)
        return 84;
    return 0;
}

int open_file(char *filepath, handle_struct_t *all)
{
    FILE *file = NULL;
    int status = 0;

    if (filepath == NULL)
        return 84;
    all->plane = NULL;
    all->nb_plane = 0;
    all->plane_index = 0;
    file = fopen(filepath, "r");
    if (file == NULL)
        return 84;
    status = read_file_content(file, all);
    fclose(file);
    if (check_script_validity(all) == 84)
        return 84;
    return status;
}
