/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** free
*/

#include "../my.h"

void free_data(data_t *all_data)
{
    if (all_data->shadow.line != NULL)
        free(all_data->shadow.line);
    if (all_data->command != NULL)
        free(all_data->command);
    if (all_data->shadow.line_separated != NULL)
        free_tab(all_data->shadow.line_separated);
    if (all_data->caller.passwd_line != NULL)
        free(all_data->caller.passwd_line);
    if (all_data->caller.passwd_line_separate != NULL)
        free_tab(all_data->caller.passwd_line_separate);
    if (all_data->caller.uid_str != NULL)
        free(all_data->caller.uid_str);
    if (all_data->target.passwd_line != NULL)
        free(all_data->target.passwd_line);
    if (all_data->target.passwd_line_separate != NULL)
        free_tab(all_data->target.passwd_line_separate);
    if (all_data->caller.group_names != NULL)
        free_tab(all_data->caller.group_names);
    if (all_data->caller.group_ids != NULL)
        free_tab(all_data->caller.group_ids);
}
