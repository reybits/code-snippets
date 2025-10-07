/**********************************************\
*
*  Simple inotify example.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <sys/inotify.h>
#include <unistd.h>

// Allow for 1024 simultanious events.
void get_event(int fd, const char* target)
{
#define BUFF_SIZE ((sizeof(inotify_event) + FILENAME_MAX) * 1024)

    // char action[81 + FILENAME_MAX] = { 0 };
    char buff[BUFF_SIZE] = { 0 };

    auto len = read(fd, buff, BUFF_SIZE);
    typeof(len) i = 0;

    while (i < len)
    {
        struct inotify_event* pevent = (inotify_event*)&buff[i];
        char action[81 + FILENAME_MAX] = { 0 };

        if (pevent->len)
        {
            strcpy(action, pevent->name);
        }
        else
        {
            strcpy(action, target);
        }

        struct Map
        {
            const unsigned mask;
            const char* desc;
        };

        constexpr const Map Mapping[] = {
            { IN_ACCESS, " was read" },
            { IN_ATTRIB, " Metadata changed" },
            { IN_CLOSE_WRITE, " opened for writing was closed" },
            { IN_CLOSE_NOWRITE, " not opened for writing was closed" },
            { IN_CREATE, " created in watched directory" },
            { IN_DELETE, " deleted from watched directory" },
            { IN_DELETE_SELF, "Watched file/directory was itself deleted" },
            { IN_MODIFY, " was modified" },
            { IN_MOVE_SELF, "Watched file/directory was itself moved" },
            { IN_MOVED_FROM, " moved out of watched directory" },
            { IN_MOVED_TO, " moved into watched directory" },
            { IN_OPEN, " was opened" },
        };
        for (const auto& m : Mapping)
        {
            if (pevent->mask & m.mask)
            {
                strcat(action, m.desc);
            }
        }

        // printf("wd=%d mask=%d cookie=%d len=%d dir=%s\n",
        //        pevent->wd, pevent->mask, pevent->cookie, pevent->len,
        //        (pevent->mask & IN_ISDIR) ? "yes" : "no");
        //
        // if (pevent->len)
        // {
        //     printf("name=%s\n", pevent->name);
        // }

        printf("%s\n", action);

        i += sizeof(inotify_event) + pevent->len;
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("%s WATCH_FILE/DIR\n", argv[0]);
        return 1;
    }

    int fd = inotify_init();
    if (fd < 0)
    {
        fprintf(stderr, "inotify_init() failed: %s\n", strerror(errno));
        return 1;
    }

    int wd = inotify_add_watch(fd, argv[1], IN_ATTRIB | IN_CREATE | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO);
    if (wd < 0)
    {
        fprintf(stderr, "inotify_add_watch() failed: %s\n", strerror(errno));
        return 1;
    }

    while (1)
    {
        get_event(fd, argv[1]);
    }

    close(fd);

    return 0;
}
