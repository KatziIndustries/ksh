#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include "ksh.h"
#include "exec.h"

int parser(char *input)
{
    char *args[MAX_ARGS];
    int argc = 0;

    char *src = input;

    while (*src && argc < MAX_ARGS - 1) {
        while (*src == ' ' || *src == '\t')
            src++;

        if (!*src)
            break;

        args[argc++] = src;

        char *dst = src;
        char quote = 0;

        while (*src) {
            if (quote) {
                if (*src == quote) {
                    quote = 0;
                    src++;
                    continue;
                }
            } else {
                if (*src == '"' || *src == '\'') {
                    quote = *src++;
                    continue;
                }

                if (*src == ' ' || *src == '\t')
                    break;
            }

            *dst++ = *src++;
        }

        if (*src)
            src++;

        *dst = '\0';
    }

    args[argc] = NULL;

    if (args[0] == NULL)
        return 1;

    // shell builtins
    if (strcmp(args[0], "cd") == 0) {
        // change directory
        chdir(args[1]);
        return 1;
    }

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }

    if (strcmp(args[0], "export") == 0) {
        if (args[1] == NULL) {
            // Print environment variables
            extern char **environ;

            for (char **env = environ; *env != NULL; env++) {
                printf("%s\n", *env);
            }

            return 1;
        }

        char *equals = strchr(args[1], '=');

        if (equals == NULL) {
            fprintf(stderr, "export: expected NAME=VALUE\n");
            return 1;
        }

        *equals = '\0';

        if (setenv(args[1], equals + 1, 1) != 0) {
            perror("export");
        }

        *equals = '=';

        return 1;
    }

    if (strcmp(args[0], "source") == 0) {
        FILE *fptr;

        fptr = fopen(args[1], "r");

        if (fptr == NULL) {
            return 1;
        }

        char line[1024];

        while (fgets(line, sizeof(line), fptr) != NULL) {
            line[strcspn(line, "\r\n")] = '\0';
            parser(line);
        }

        fclose(fptr);

        return 1;
    }

    exec(argc,args);

    return 1;
}
