#include <stdio.h>
#include <stdlib.h>
char *get_next_line(int fd);
int main(void){
    char *s;
    while ((s = get_next_line(0))) { printf("%s", s); free(s); }
}
