/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** find_line
*/

#include "../my.h"

int check_line(char *line)
{
    if (line == "cc")
        return 1;
    else
        return 0;
}

int find_line(char *path)
{
    FILE *file_data = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        if (check_line(line)){
            //ce qu'on veux faire de la ligne
            break;
        }
    }
    free(line);
    fclose(file_data);
    return 0;
}
