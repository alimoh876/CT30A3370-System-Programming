/* Specification: LUT Project 1; https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
typedef struct Node { char *line; size_t len; struct Node *next; } Node;
static void fail(const char *msg) { fprintf(stderr,"%s\n",msg); exit(1); }
static void file_error(const char *name) { fprintf(stderr,"error: cannot open file '%s'\n",name); exit(1); }
int main(int argc,char **argv) {
    if(argc>3) fail("usage: reverse <input> <output>");
    FILE *in=stdin,*out=stdout;
    if(argc>1 && !(in=fopen(argv[1],"r"))) file_error(argv[1]);
    /* Compare inode/device before opening output, including hard links. */
    if(argc==3) {
        struct stat a,b;
        if(fstat(fileno(in),&a)==0 && stat(argv[2],&b)==0 && a.st_dev==b.st_dev && a.st_ino==b.st_ino) fail("Input and output file must differ");
        if(!(out=fopen(argv[2],"w"))) file_error(argv[2]);
    }
    Node *head=NULL; char *line=NULL; size_t cap=0; ssize_t n;
    /* Transfer ownership of each dynamically sized line to the stack. */
    while((n=getline(&line,&cap,in))>=0) {
        Node *p=malloc(sizeof *p); if(!p) fail("malloc failed");
        *p=(Node){line,(size_t)n,head}; head=p; line=NULL; cap=0;
    }
    if(!feof(in)) fail(errno==ENOMEM ? "malloc failed" : "read failed");
    free(line);
    while(head) { Node *p=head; if(fwrite(p->line,1,p->len,out)!=p->len) fail("write failed"); head=p->next; free(p->line); free(p); }
    if(in!=stdin) fclose(in);
    if(out!=stdout && fclose(out)!=0) fail("write failed");
    return 0;
}
