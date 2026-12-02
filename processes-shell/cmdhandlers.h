

struct path_t {
    char** envp;
    int count;
};

int exit_handler(char **args);
int cd_handler(char **args);
int add_path(struct path_t *pathes, char *path);
int path_handler(struct path_t *path, char **args);