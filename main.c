#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

static void run(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) { perror("open"); return; }
    for (int i = 1;; i++) {
        char *s = get_next_line(fd);
        if (!s) break;
        printf("[%02d] «", i);
	printf("%s", s);
        printf("»\n");
        free(s);
    }
    close(fd);
}
int main(int argc, char **argv) {
    if (argc == 1) run("empty.txt"); else for (int i=1;i<argc;i++) run(argv[i]);
}

