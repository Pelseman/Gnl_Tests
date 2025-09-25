#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int main(void){
    int A = open("a.txt", O_RDONLY);
    int B = open("b.txt", O_RDONLY);
    if (A<0||B<0){perror("open"); return 1;}
    for (;;) {
        char *sa = get_next_line(A);
        char *sb = get_next_line(B);
        if (!sa && !sb) break;
        if (sa){ printf("A: %s", sa); free(sa); }
        if (sb){ printf("B: %s", sb); free(sb); }
    }
    close(A); close(B);
}
