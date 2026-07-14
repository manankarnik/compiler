#ifndef UTILS_H
#define UTILS_H

void *read_file(char *path, long *file_size);

#ifdef UTILS_IMPLEMENTATION

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

void *read_file(char *path, long *file_size)
{
    int fd = open(path, O_RDONLY);
    if (fd == -1) return NULL;

    struct stat statbuf;
    fstat(fd, &statbuf);

    void *data = malloc(statbuf.st_size);

    long done = 0;
    while (done < statbuf.st_size) {
        done += read(fd, data + done, statbuf.st_size - done);
    }
    *file_size = statbuf.st_size;

    return data;
}

#endif // UTILS_IMPLEMENTATION
#endif // UTILS_H
