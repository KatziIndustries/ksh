#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>

char *expand_ps1(const char *ps1)
{
    char *result = malloc(4096);
    if (!result) return NULL;

    char *p = result;

    for (int i = 0; ps1[i] != '\0'; i++) {
        if (ps1[i] == '\\' && ps1[i + 1] != '\0') {
            i++;

            switch (ps1[i]) {
                case 'u': {
                    struct passwd *pw = getpwuid(getuid());
                    p += sprintf(p, "%s", pw ? pw->pw_name : "?");
                    break;
                }

                case 'h': {
                    char hostname[256] = "?";
                    gethostname(hostname, sizeof(hostname));
                    hostname[sizeof(hostname) - 1] = '\0';

                    // Short hostname (before first dot)
                    char *dot = strchr(hostname, '.');
                    if (dot) *dot = '\0';

                    p += sprintf(p, "%s", hostname);
                    break;
                }

                case 'w': {
                    char cwd[PATH_MAX];

                    if (getcwd(cwd, sizeof(cwd)))
                        p += sprintf(p, "%s", cwd);
                    else
                        p += sprintf(p, "?");

                    break;
                }

                case 'e':
                    *p++ = '\x1B';
                    break;

                case '\\':
                    *p++ = '\\';
                    break;

                default:
                    *p++ = '\\';
                    *p++ = ps1[i];
                    break;
            }
        } else {
            *p++ = ps1[i];
        }
    }

    *p = '\0';
    return result;
}

void print_prompt(char *ps1)
{
    printf(
        expand_ps1(ps1)
    );
}
