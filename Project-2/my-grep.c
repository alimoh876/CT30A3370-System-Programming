/* LUT Project 2; specification: https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int scan(FILE *f,const char *term) {
    char *line=NULL; size_t cap=0; ssize_t n;
    /* getline handles arbitrary line lengths; strstr is case-sensitive. */
    while((n=getline(&line,&cap,f))>=0) if(strstr(line,term)) fwrite(line,1,(size_t)n,stdout);
    int bad=!feof(f); free(line); return bad;
}
int main(int argc,char **argv) {
    if(argc<2){puts("my-grep: searchterm [file ...]");return 1;}
    if(argc==2)return scan(stdin,argv[1]);
    for(int i=2;i<argc;i++){FILE *f=fopen(argv[i],"r");if(!f){puts("my-grep: cannot open file");return 1;}int bad=scan(f,argv[1]);fclose(f);if(bad)return 1;}
    return 0;
}
