/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** verif
*/

#include "../my.h"

static void print_help(void)
{
    my_putstr("usage: ./my_sudo -h\n");
    my_putstr("usage: ./my_sudo [-ug] [command [args ...]]\n");
    exit(0);
}

static void create_command(int *i, char **argv,
    int argc, data_t *all_data)
{
    int i_command = 0;

    all_data->command = malloc(sizeof(char*) * ((argc - (*i)) + 1));
    all_data->command[argc - (*i)] = NULL;
    for (; *i < argc; (*i)++){
        all_data->command[i_command] = argv[*i];
        i_command++;
    }
}

static int set_info_tag_command_set(int *i, char **argv,
    int argc, data_t *all_data)
{
    if (argv[*i][0] == '-'){
        if (argv[*i][1] == 'u' && argv[*i][2] == '\0' && ((*i + 2) < argc)){
            all_data->new_user_passwd.name = argv[*i + 1];
            (*i)++;
            return 0;
        }
        if (argv[*i][1] == 'g' && argv[*i][2] == '\0' && ((*i + 2) < argc)){
            all_data->who_group = argv[*i + 1];
            (*i)++;
            return 0;
        }
        return 84;
    }
    create_command(i, argv, argc, all_data);
    return 0;
}

static void set_line_user(data_t *all_data)
{
    all_data->user_passwd.uid_str = my_nbr_to_str(all_data->user_passwd.uid);
    find_info("/etc/passwd", all_data->user_passwd.uid_str, 2,
        &all_data->user_passwd.line);
    if (all_data->user_passwd.line == NULL){
        write(2, "User not find in passwd\n", 24);
        free_use(all_data);
        exit(84);
    }
    all_data->user_passwd.line_separated =
        split(all_data->user_passwd.line, ':');
}

static void set_info_user(data_t *all_data)
{
    all_data->user_passwd.uid = getuid();
    all_data->user_passwd.guid = getgid();
    set_line_user(all_data);
    all_data->user_passwd.name = all_data->user_passwd.line_separated[0];
}

static void set_default_group(data_t *all_data)
{
    char *line = NULL;
    char **line_separated;
    char *gid_str = my_nbr_to_str(all_data->user_passwd.guid);

    all_data->user_passwd.list_group = malloc(sizeof(char *) * 2);
    all_data->user_passwd.list_gid = malloc(sizeof(char *) * 2);
    all_data->user_passwd.list_group[1] = NULL;
    all_data->user_passwd.list_gid[1] = NULL;
    find_info("/etc/group", gid_str, 2, &line);
    line_separated = split(line, ':');
    all_data->user_passwd.list_group[0] = my_strdup(line_separated[0]);
    all_data->user_passwd.list_gid[0] = my_strdup(gid_str);
    free_ch_split(line_separated);
    free(gid_str);
    free(line);
}

int set_info(char **argv, int argc, data_t *all_data)
{
    if (argc == 2 && (my_strcmp(argv[1], "-h") == 0))
        print_help();
    for (int i = 1; i < argc; i++){
        if (set_info_tag_command_set(&i, argv, argc, all_data) == 84)
            return 84;
    }
    set_info_user(all_data);
    set_default_group(all_data);
    find_group("/etc/group", all_data->user_passwd.name,
        3, &all_data->user_passwd);
    return 0;
}

void set_line_perm(data_t *all_data)
{
    find_info("/etc/shadow", all_data->user_passwd.name, 0,
        &all_data->shadow.line);
    if (all_data->shadow.line == NULL){
        write(2, "User not find in shadow\n", 24);
        free_use(all_data);
        exit(84);
    }
    all_data->shadow.line_separated = split(all_data->shadow.line, ':');
}
